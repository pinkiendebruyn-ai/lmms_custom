#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "StudioNotebookControlDialog.h"

namespace lmms
{

class StudioNotebook;

class StudioNotebookControls : public EffectControls
{
	Q_OBJECT
public:
	StudioNotebookControls(StudioNotebook* effect);
	~StudioNotebookControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "StudioNotebookControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::StudioNotebookControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	StudioNotebook* m_effect;
	FloatModel m_mixModel;

	friend class gui::StudioNotebookControlDialog;
	friend class StudioNotebook;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
