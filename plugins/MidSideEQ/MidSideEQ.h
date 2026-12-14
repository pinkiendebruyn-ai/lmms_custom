#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "MidSideEQControls.h"

namespace lmms
{

class MidSideEQ : public Effect
{
public:
	MidSideEQ(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~MidSideEQ() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	MidSideEQControls m_controls;

	friend class MidSideEQControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
