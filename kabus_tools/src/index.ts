// //////////////////////////////////////////////////////////////
// 3D Gamestudio - WRS Tool
// //////////////////////////////////////////////////////////////

import fs from 'node:fs'
import path from 'node:path'
import { BinaryWriter, cmdExec, xor } from './utils'

// -------------------- Constants --------------------
const dependencies = {
  bmsExe: path.join(__dirname, './external/quickbms.exe'),
  lzssScript: path.join(__dirname, './external/lzssBig.bms'),
  studioExe: path.join(__dirname, './external/gamestudio.bms'),
} as const

const input = {
  commandType: process.argv[2] as 'export' | 'import',
  fileName: process.argv[3],
}

// -------------------- Validation --------------------
function printUsageAndExit(): never {
  console.log(`iseeeva's WRS Tool
Usage:
  blabla.exe <export|import> <*.wrs|directory>`)
  process.exit(1)
}

if (!input.commandType || !input.fileName) {
  printUsageAndExit()
}

for (const depPath of Object.values(dependencies)) {
  if (!fs.existsSync(depPath)) {
    console.error(`${path.basename(depPath)} is missing. Please re-download the tool.`)
    process.exit(1)
  }
}

// -------------------- Export Function --------------------
function exportWRS(filePath: string): void {
  const file = path.resolve(filePath)
  if (!fs.existsSync(file)) {
    throw new Error(`${path.basename(file)} not found.`)
  }

  const outputDir = path.join(path.dirname(file), path.parse(file).name)
  if (!fs.existsSync(outputDir)) {
    fs.mkdirSync(outputDir, { recursive: true })
  }

  cmdExec(`"${dependencies.bmsExe}" -o "${dependencies.studioExe}" "${file}" "${outputDir}"`)
  console.log(`${path.basename(outputDir)} export finished.`)
}

// -------------------- Import Function --------------------
function importWRS(directoryPath: string): void {
  const dir = path.resolve(directoryPath)
  if (!fs.existsSync(dir)) {
    throw new Error(`${path.basename(dir)} directory not found.`)
  }

  const outputFilename = path.join(path.dirname(dir), `${path.basename(dir)}.wrs`)
  fs.writeFileSync(outputFilename, '') // Clear file if exists
  const output = fs.createWriteStream(outputFilename, { flags: 'a' })

  const entries = fs.readdirSync(dir)
  entries.forEach((name, index) => {
    const currentFile = path.join(dir, name)

    if (fs.lstatSync(currentFile).isDirectory()) {
      console.error(`WRS archives do not support directories. Please remove all folders from "${dir}".`)
      process.exit(1)
    }

    if (index === 0) {
      output.write(Buffer.from('57525332', 'hex')) // WRS2 magic
    }

    // ---- File Header ----
    const header = Buffer.alloc(40)
    const filenameBytes = Buffer.from(path.basename(currentFile), 'binary')
    const xoredFilename = new Uint8Array(xor(filenameBytes, Buffer.from('A5', 'hex').toString('binary')))

    if (xoredFilename.length > 32) {
      throw new Error(`Filename "${path.basename(currentFile)}" is too long (${xoredFilename.length} bytes). It must be 36 bytes or fewer.`)
    }

    header.set(xoredFilename.subarray(0, Math.min(32, xoredFilename.length)), 0)
    const originalSize = fs.readFileSync(currentFile).length
    header.set(BinaryWriter.toUInt32BE(originalSize), 36)

    // ---- Compression ----
    cmdExec(`"${dependencies.bmsExe}" -o "${dependencies.lzssScript}" "${currentFile}" "${dir}"`)
    const compressedData = fs.readFileSync(currentFile)
    header.set(BinaryWriter.toUInt32BE(compressedData.length), 32)

    // ---- Write Output ----
    output.write(header)
    output.write(compressedData)

    console.log(`[${path.basename(output.path as string)}] - ADDED: ${name}`)
  })

  output.end()
  console.log(`${path.basename(outputFilename)} import finished.`)
}

// -------------------- Main --------------------
switch (input.commandType) {
  case 'export':
    exportWRS(input.fileName)
    break
  case 'import':
    importWRS(input.fileName)
    break
  default:
    printUsageAndExit()
}
