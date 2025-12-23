import { execSync } from 'node:child_process'

export function cmdExec(cmd: string) {
  try {
    execSync(cmd, {
      stdio: ['pipe', 'pipe', 'ignore'],
    })
  }
  catch (error) {
    throw new Error(error.message)
  }
}

export function xor(input: Buffer, key: string) {
  let output = ''
  const binput = input.toString('binary')
  while (key.length < binput.length) key += key
  for (let i = 0; i < binput.length; i++) {
    const inputA = binput[i].charCodeAt(0)
    const keyA = key[i].charCodeAt(0)
    const xorValue = inputA ^ keyA
    let xorHex = xorValue.toString(16)
    if (xorHex.length < 2)
      xorHex = `0${xorHex}`
    output += xorHex
  }
  return Buffer.from(output, 'hex')
}

export class BinaryWriter {
  private buffer: Buffer
  public offset: number = 0

  constructor(initialSize: number = 1024) {
    this.buffer = Buffer.alloc(initialSize)
  }

  // #region UInt8
  writeUInt8(value: number): void {
    this.buffer.writeUInt8(value, this.offset)
    this.offset += 1
  }

  static toUInt8(value: number): Buffer {
    const buffer = Buffer.alloc(1)
    buffer.writeUInt8(value, 0)
    return buffer
  }
  // #endregion

  // #region UInt16
  writeUInt16LE(value: number): void {
    this.buffer.writeUInt16LE(value, this.offset)
    this.offset += 2
  }

  static toUInt16LE(value: number): Buffer {
    const buffer = Buffer.alloc(2)
    buffer.writeUInt16LE(value, 0)
    return buffer
  }

  writeUInt16BE(value: number): void {
    this.buffer.writeUInt16BE(value, this.offset)
    this.offset += 2
  }

  static toUInt16BE(value: number): Buffer {
    const buffer = Buffer.alloc(2)
    buffer.writeUInt16BE(value, 0)
    return buffer
  }
  // #endregion

  // #region UInt32
  writeUInt32LE(value: number): void {
    this.buffer.writeUInt32LE(value, this.offset)
    this.offset += 4
  }

  static toUInt32LE(value: number): Buffer {
    const buffer = Buffer.alloc(4)
    buffer.writeUInt32LE(value, 0)
    return buffer
  }

  writeUInt32BE(value: number): void {
    this.buffer.writeUInt32BE(value, this.offset)
    this.offset += 4
  }

  static toUInt32BE(value: number): Buffer {
    const buffer = Buffer.alloc(4)
    buffer.writeUInt32BE(value, 0)
    return buffer
  }
  // #endregion

  // #region Float32
  writeFloat32LE(value: number): void {
    this.buffer.writeFloatLE(value, this.offset)
    this.offset += 4
  }

  static toFloat32LE(value: number): Buffer {
    const buffer = Buffer.alloc(4)
    buffer.writeFloatLE(value, 0)
    return buffer
  }

  writeFloat32BE(value: number): void {
    this.buffer.writeFloatBE(value, this.offset)
    this.offset += 4
  }

  static toFloat32BE(value: number): Buffer {
    const buffer = Buffer.alloc(4)
    buffer.writeFloatBE(value, 0)
    return buffer
  }
  // #endregion

  getBuffer(): Buffer {
    return this.buffer.subarray(0, this.offset)
  }
}
