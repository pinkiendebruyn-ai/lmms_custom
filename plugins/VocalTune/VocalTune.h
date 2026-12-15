#ifndef LMMS_VOCALTUNE_H
#define LMMS_VOCALTUNE_H

#include "Effect.h"
#include "VocalTuneControls.h"

namespace lmms
{

class VocalTune : public Effect
{
public:
	VocalTune(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~VocalTune() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	VocalTuneControls m_controls;

	friend class VocalTuneControls;
};

} // namespace lmms

#endif // LMMS_VocalTune_H
