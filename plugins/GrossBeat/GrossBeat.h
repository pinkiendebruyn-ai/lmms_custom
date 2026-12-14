#ifndef LMMS_TAPEDELAY_H
#define LMMS_TAPEDELAY_H

#include "Effect.h"
#include "GrossBeatControls.h"

namespace lmms
{

class GrossBeat : public Effect
{
public:
	GrossBeat(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~GrossBeat() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	GrossBeatControls m_controls;

	friend class GrossBeatControls;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_H
