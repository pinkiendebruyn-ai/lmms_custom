#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "TapeDelayControls.h"

namespace lmms
{

class TapeDelay : public Effect
{
public:
	TapeDelay(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~TapeDelay() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	TapeDelayControls m_controls;

	friend class TapeDelayControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
