#ifndef LMMS_MasterStrip_H
#define LMMS_MasterStrip_H

#include "Effect.h"
#include "MasterStripControls.h"

namespace lmms
{

class MasterStripEffect : public Effect
{
public:
	MasterStripEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~MasterStripEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	MasterStripControls m_controls;

	friend class MasterStripControls;
};

} // namespace lmms

#endif // LMMS_MasterStrip_H
