#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "VocoderProControls.h"

namespace lmms
{

class VocoderPro : public Effect
{
public:
	VocoderPro(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~VocoderPro() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	VocoderProControls m_controls;

	friend class VocoderProControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
