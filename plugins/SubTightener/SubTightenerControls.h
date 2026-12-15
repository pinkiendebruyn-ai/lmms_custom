#ifndef LMMS_SubTightener_CONTROLS_H
#define LMMS_SubTightener_CONTROLS_H

#include "EffectControls.h"
#include "SubTightenerControlDialog.h"

namespace lmms
{

class SubTightenerEffect;

class SubTightenerControls : public EffectControls
{
	Q_OBJECT
public:
	SubTightenerControls(SubTightenerEffect* effect);
	~SubTightenerControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "SubTightenerControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::SubTightenerControlDialog(this);
	}
	int controlCount() override { return 4; }

private:
	SubTightenerEffect* m_effect;

	FloatModel m_mono_hzModel;
	FloatModel m_punchModel;
	FloatModel m_mud_cutModel;
	FloatModel m_mixModel;

	friend class gui::SubTightenerControlDialog;
	friend class SubTightenerEffect;
};

} // namespace lmms

#endif // LMMS_SubTightener_CONTROLS_H
