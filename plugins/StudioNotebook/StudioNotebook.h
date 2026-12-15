#ifndef LMMS_STUDIONOTEPAD_H
#define LMMS_STUDIONOTEPAD_H

#include "Effect.h"
#include "StudioNotebookControls.h"

namespace lmms
{

class StudioNotebook : public Effect
{
public:
	StudioNotebook(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~StudioNotebook() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	StudioNotebookControls m_controls;

	friend class StudioNotebookControls;
};

} // namespace lmms

#endif // LMMS_STUDIONOTEPAD_H
