#ifndef LMMS_RAVEPUMP_H
#define LMMS_RAVEPUMP_H

#include "Effect.h"
#include "TransientShaperControls.h"

namespace lmms
{

class TransientShaperEffect : public Effect
{
public:
	TransientShaperEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~TransientShaperEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	TransientShaperControls m_controls;

	friend class TransientShaperControls;
};

} // namespace lmms

#endif // LMMS_RAVEPUMP_H
