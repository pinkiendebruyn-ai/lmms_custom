#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "ScriptLabControlDialog.h"

namespace lmms
{

class ScriptLab;

class ScriptLabControls : public EffectControls
{
	Q_OBJECT
public:
	ScriptLabControls(ScriptLab* effect);
	~ScriptLabControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ScriptLabControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ScriptLabControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	ScriptLab* m_effect;
	FloatModel m_mixModel;

	friend class gui::ScriptLabControlDialog;
	friend class ScriptLab;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
