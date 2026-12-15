#ifndef LMMS_CosmicHall_H
#define LMMS_CosmicHall_H

#include "Effect.h"
#include "CosmicHallControls.h"

namespace lmms
{

class CosmicHall : public Effect
{
public:
	CosmicHall(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~CosmicHall() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	CosmicHallControls m_controls;

	friend class CosmicHallControls;
};

} // namespace lmms

#endif // LMMS_CosmicHall_H
