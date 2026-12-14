#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "WaveCandyControls.h"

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

private:
	WaveCandyControls m_controls;

	friend class WaveCandyControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
