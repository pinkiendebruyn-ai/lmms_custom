#ifndef LMMS_RavePump_H
#define LMMS_RavePump_H

#include "Effect.h"
#include "RavePumpControls.h"

namespace lmms
{

class RavePumpEffect : public Effect
{
public:
	RavePumpEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~RavePumpEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	RavePumpControls m_controls;

	friend class RavePumpControls;
};

} // namespace lmms

#endif // LMMS_RavePump_H
