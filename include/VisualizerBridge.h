#ifndef LMMS_VISUALIZER_BRIDGE_H
#define LMMS_VISUALIZER_BRIDGE_H

#include <atomic>
#include <cstdint>

namespace lmms
{

class VisualizerBridge
{
public:
	static void init();
	static void shutdown();
	static void update(float peakL, float peakR, float rmsL, float rmsR, float bpm, long tick);

private:
	static std::atomic<float> s_peakL;
	static std::atomic<float> s_peakR;
	static std::atomic<float> s_rmsL;
	static std::atomic<float> s_rmsR;
	static std::atomic<float> s_bpm;
	static std::atomic<long> s_tick;
#ifdef _WIN32
	static void* s_socket;
#else
	static int s_socket;
#endif
	static bool s_ready;
};

} // namespace lmms

#endif
