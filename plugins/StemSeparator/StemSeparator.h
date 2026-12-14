#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "StemSeparatorControls.h"

namespace lmms
{

class StemSeparator : public Effect
{
public:
	StemSeparator(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~StemSeparator() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	StemSeparatorControls m_controls;

	friend class StemSeparatorControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
