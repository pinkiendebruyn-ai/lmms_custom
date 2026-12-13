#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "ModRackControls.h"

namespace lmms
{

class ModRack : public Effect
{
public:
	ModRack(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ModRack() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	ModRackControls m_controls;

	friend class ModRackControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
