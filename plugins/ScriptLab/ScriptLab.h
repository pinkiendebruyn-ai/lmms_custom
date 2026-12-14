#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "ScriptLabControls.h"

namespace lmms
{

class ScriptLab : public Effect
{
public:
	ScriptLab(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ScriptLab() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	ScriptLabControls m_controls;

	friend class ScriptLabControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
