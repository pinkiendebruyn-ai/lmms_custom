#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "AmpCabSimControls.h"

namespace lmms
{

class AmpCabSim : public Effect
{
public:
	AmpCabSim(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~AmpCabSim() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	AmpCabSimControls m_controls;

	friend class AmpCabSimControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
