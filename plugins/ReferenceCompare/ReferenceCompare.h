#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "ReferenceCompareControls.h"

namespace lmms
{

class ReferenceCompare : public Effect
{
public:
	ReferenceCompare(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ReferenceCompare() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	ReferenceCompareControls m_controls;

	friend class ReferenceCompareControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
