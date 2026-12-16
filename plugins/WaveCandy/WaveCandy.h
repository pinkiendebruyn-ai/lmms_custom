#ifndef LMMS_WAVECANDY_H
#define LMMS_WAVECANDY_H

#include "Effect.h"
#include "WaveCandyControls.h"

#include <array>

namespace lmms
{

class WaveCandy : public Effect
{
public:
	WaveCandy(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~WaveCandy() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

	const std::array<float, 2048>& ringBuffer() const
	{
		return m_ring;
	}

	void setRing(const std::array<float, 2048>& ring)
	{
		m_ring = ring;
	}

private:
	WaveCandyControls m_controls;
	std::array<float, 2048> m_ring;
	std::size_t m_ringPos = 0;
};

} // namespace lmms

#endif // LMMS_WAVECANDY_H
