#ifndef LMMS_ConvolutionReverb_H
#define LMMS_ConvolutionReverb_H

#include "Effect.h"
#include "ConvolutionReverbControls.h"

namespace lmms
{

class ConvolutionReverbEffect : public Effect
{
public:
	ConvolutionReverbEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ConvolutionReverbEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	ConvolutionReverbControls m_controls;

	friend class ConvolutionReverbControls;
};

} // namespace lmms

#endif // LMMS_ConvolutionReverb_H
