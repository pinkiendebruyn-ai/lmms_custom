#ifndef LMMS_StereoImager_H
#define LMMS_StereoImager_H

#include "Effect.h"
#include "StereoImagerControls.h"

namespace lmms
{

class StereoImagerEffect : public Effect
{
public:
	StereoImagerEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~StereoImagerEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	StereoImagerControls m_controls;

	friend class StereoImagerControls;
};

} // namespace lmms

#endif // LMMS_StereoImager_H
