///////////////////////////////////////////////////////////////////////
// Preprocessor Directives

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdlib>
#include <string>

#define DLL_USE
#include "./Acknex/include/adll.h"
#include "./Utils/Discord/Discord.hpp"
#include "./Utils/Common/Number.hpp"
#include "./Utils/Common/Parse.hpp"
#include "./Utils/Ini/Ini.hpp"

///////////////////////////////////////////////////////////////////////
// DLL Entry Point

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
	// Ensure Acknex engine is bound when DLL is loaded
	engine_bind();
	return TRUE;
}

///////////////////////////////////////////////////////////////////////
// Discord RPC Functions

Discord::RPC* DiscordRpcVar = new (std::nothrow) Discord::RPC();

KABUS_API bool DiscordRPC_TryConnect(STRING* appId)
{
	if (!DiscordRpcVar) {
		error("Failed to create Discord RPC instance.");
		return false;
	}

	DiscordRpcVar->TryConnect(_CHR(appId));
	return true;
}

KABUS_API bool DiscordRPC_IsConnected()
{
	return DiscordRpcVar && DiscordRpcVar->IsConnected();
}

KABUS_API void DiscordRPC_TryDisconnect()
{
	if (!DiscordRPC_IsConnected()) return;
	DiscordRpcVar->TryDisconnect();
}

KABUS_API void DiscordRPC_SetStateDetails(STRING* details, STRING* state)
{
	if (!DiscordRPC_IsConnected()) return;

	Discord::PresenceInfo info;
	info.details = _CHR(details);
	info.state = _CHR(state);

	DiscordRpcVar->SetPresence(info);
}

///////////////////////////////////////////////////////////////////////
// INI Functions

Ini* IniVar = new (std::nothrow) Ini("K22.ini");

KABUS_API bool INI_IsInitialized()
{
	if (!IniVar) {
		error("Ini not initialized.");
		return false;
	}

	return true;
}

KABUS_API char* INI_GetVariable(STRING* variable)
{
	if (!INI_IsInitialized()) return nullptr;
	std::string value = IniVar->Get(_CHR(variable));
	return _strdup(value.c_str());
}

KABUS_API void INI_SetVariable(STRING* variable, STRING* value)
{
	if (!INI_IsInitialized()) return;
	IniVar->Set(_CHR(variable), _CHR(value));
}

///////////////////////////////////////////////////////////////////////
// Parsing Functions

KABUS_API char* Parse_EscapeChar(STRING* input)
{
	std::string escaped = Parse::Escape(_CHR(input));
	return _strdup(escaped.c_str());
}