#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "HarmonicExciterControls.h"

namespace lmms
{

class HarmonicExciter : public Effect
{
public:
	HarmonicExciter(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~HarmonicExciter() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	HarmonicExciterControls m_controls;

	friend class HarmonicExciterControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
