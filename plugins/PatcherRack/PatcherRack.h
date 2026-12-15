#ifndef LMMS_PATCHERRACK_H
#define LMMS_PATCHERRACK_H

#include "Effect.h"
#include "PatcherRackControls.h"

namespace lmms
{

class PatcherRack : public Effect
{
public:
	PatcherRack(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~PatcherRack() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	PatcherRackControls m_controls;

	friend class PatcherRackControls;
};

} // namespace lmms

#endif // LMMS_PatcherRack_H
