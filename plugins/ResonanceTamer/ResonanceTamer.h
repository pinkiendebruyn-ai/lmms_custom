#ifndef LMMS_RESONANCETAMER_H
#define LMMS_RESONANCETAMER_H

#include "Effect.h"
#include "ResonanceTamerControls.h"

namespace lmms
{

class ResonanceTamer : public Effect
{
public:
	ResonanceTamer(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ResonanceTamer() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	ResonanceTamerControls m_controls;

	friend class ResonanceTamerControls;
};

} // namespace lmms

#endif // LMMS_ResonanceTamer_H
