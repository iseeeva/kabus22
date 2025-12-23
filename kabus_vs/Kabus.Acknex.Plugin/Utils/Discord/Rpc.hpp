#pragma once
#include <chrono>
#include <string>
using namespace std;

#include "./include/discord_register.h"
#include "./include/discord_rpc.h"

namespace Discord {
	struct PresenceInfo {
		string state = "Bekleniyor";
		string details = "RPC Baþlatýlýyor";
		string imageKey = "rpc_icon";
		string imageText = "Kabus 22";
		int64_t startTimestamp = 0;
		int64_t endTimestamp = 0;
	};

	class RPC {
	public:
		RPC() {

		};

		~RPC() {
			TryDisconnect();
		};

		bool IsConnected() const { return isConnected; }

		void TryConnect(const char* appId) {
			if (isConnected) return;
			DiscordEventHandlers handlers{};
			Discord_Initialize(appId, &handlers, 1, nullptr);
			isConnected = true;
			Refresh();
		};

		void TryDisconnect() {
			if (!isConnected) return;
			Discord_Shutdown();
			isConnected = false;
		};

		void Refresh() {
			if (!isConnected) return;
			Update();
		};

		void SetPresence(const PresenceInfo& info) {
			presence = info;
			if (presence.startTimestamp == 0)
				presence.startTimestamp = CurrentTime();
			Refresh();
		};

		void ClearTimestamps() {
			presence.startTimestamp = 0;
			presence.endTimestamp = 0;
			Refresh();
		};

	private:
		PresenceInfo presence;
		bool isConnected = false;

		void Update() {
			DiscordRichPresence p{};
			p.state = presence.state.c_str();
			p.details = presence.details.c_str();
			p.startTimestamp = presence.startTimestamp;
			p.endTimestamp = presence.endTimestamp;
			p.largeImageKey = presence.imageKey.c_str();
			p.largeImageText = presence.imageText.c_str();
			p.instance = 1;
			Discord_UpdatePresence(&p);
		};

		int64_t CurrentTime() {
			return chrono::duration_cast<chrono::seconds>(
				chrono::system_clock::now().time_since_epoch()
			).count();
		};
	};
}
