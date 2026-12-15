#ifndef LMMS_SubTightener_H
#define LMMS_SubTightener_H

#include "Effect.h"
#include "SubTightenerControls.h"

namespace lmms
{

class SubTightenerEffect : public Effect
{
public:
	SubTightenerEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~SubTightenerEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	SubTightenerControls m_controls;

	friend class SubTightenerControls;
};

} // namespace lmms

#endif // LMMS_SubTightener_H
