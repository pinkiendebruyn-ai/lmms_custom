#ifndef LMMS_ACIDSHAPER_H
#define LMMS_ACIDSHAPER_H

#include "Effect.h"
#include "AcidShaperControls.h"

namespace lmms
{

class AcidShaperEffect : public Effect
{
public:
	AcidShaperEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~AcidShaperEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	AcidShaperControls m_controls;

	friend class AcidShaperControls;
};

} // namespace lmms

#endif // LMMS_ACIDSHAPER_H
