#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "GlitchTapeControls.h"

namespace lmms
{

class GlitchTape : public Effect
{
public:
	GlitchTape(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~GlitchTape() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	GlitchTapeControls m_controls;

	friend class GlitchTapeControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
