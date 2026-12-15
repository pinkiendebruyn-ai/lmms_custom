#ifndef LMMS_CONTROLSURFACE_H
#define LMMS_CONTROLSURFACE_H

#include "Effect.h"
#include "ControlSurfaceControls.h"

namespace lmms
{

class ControlSurface : public Effect
{
public:
	ControlSurface(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ControlSurface() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	ControlSurfaceControls m_controls;

	friend class ControlSurfaceControls;
};

} // namespace lmms

#endif // LMMS_CONTROLSURFACE_H
