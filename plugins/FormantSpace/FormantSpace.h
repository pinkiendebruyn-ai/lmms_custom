#ifndef LMMS_SUBTIGHTENER_H
#define LMMS_SUBTIGHTENER_H

#include "Effect.h"
#include "FormantSpaceControls.h"

namespace lmms
{

class FormantSpaceEffect : public Effect
{
public:
	FormantSpaceEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~FormantSpaceEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	FormantSpaceControls m_controls;

	friend class FormantSpaceControls;
};

} // namespace lmms

#endif // LMMS_SUBTIGHTENER_H
