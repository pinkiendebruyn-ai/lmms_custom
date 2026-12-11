#include "VisualizerBridge.h"

#include <cstdio>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace lmms
{

std::atomic<float> VisualizerBridge::s_peakL{0.0f};
std::atomic<float> VisualizerBridge::s_peakR{0.0f};
std::atomic<float> VisualizerBridge::s_rmsL{0.0f};
std::atomic<float> VisualizerBridge::s_rmsR{0.0f};
std::atomic<float> VisualizerBridge::s_bpm{0.0f};
std::atomic<long> VisualizerBridge::s_tick{0};

#ifdef _WIN32
void* VisualizerBridge::s_socket = nullptr;
#else
int VisualizerBridge::s_socket = -1;
#endif
bool VisualizerBridge::s_ready = false;

void VisualizerBridge::init()
{
#ifdef _WIN32
	WSADATA wsa;
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { return; }
	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (sock == INVALID_SOCKET) { return; }
	u_long mode = 1;
	ioctlsocket(sock, FIONBIO, &mode);
	s_socket = reinterpret_cast<void*>(sock);
#else
	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock < 0) { return; }
	int flags = fcntl(sock, F_GETFL, 0);
	fcntl(sock, F_SETFL, flags | O_NONBLOCK);
	s_socket = sock;
#endif
	s_ready = true;
}

void VisualizerBridge::shutdown()
{
	if (!s_ready) { return; }
#ifdef _WIN32
	closesocket(reinterpret_cast<SOCKET>(s_socket));
	WSACleanup();
#else
	close(s_socket);
#endif
	s_ready = false;
}

void VisualizerBridge::update(float peakL, float peakR, float rmsL, float rmsR, float bpm, long tick)
{
	s_peakL.store(peakL, std::memory_order_relaxed);
	s_peakR.store(peakR, std::memory_order_relaxed);
	s_rmsL.store(rmsL, std::memory_order_relaxed);
	s_rmsR.store(rmsR, std::memory_order_relaxed);
	s_bpm.store(bpm, std::memory_order_relaxed);
	s_tick.store(tick, std::memory_order_relaxed);

	if (!s_ready) { return; }

	char buf[128];
	int len = std::snprintf(buf, sizeof(buf),
		"{\"pl\":%.3f,\"pr\":%.3f,\"rl\":%.3f,\"rr\":%.3f,\"bpm\":%.2f,\"tick\":%ld}",
		peakL, peakR, rmsL, rmsR, bpm, tick);

	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(19876);
	inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

#ifdef _WIN32
	sendto(reinterpret_cast<SOCKET>(s_socket), buf, len, 0,
		reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
#else
	sendto(s_socket, buf, len, 0, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
#endif
}

} // namespace lmms
