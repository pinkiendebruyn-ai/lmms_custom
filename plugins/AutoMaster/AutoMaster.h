#ifndef LMMS_AutoMaster_H
#define LMMS_AutoMaster_H

#include "Effect.h"
#include "AutoMasterControls.h"

namespace lmms
{

class AutoMaster : public Effect
{
public:
	AutoMaster(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~AutoMaster() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	AutoMasterControls m_controls;

	friend class AutoMasterControls;
};

} // namespace lmms

#endif // LMMS_AutoMaster_H
