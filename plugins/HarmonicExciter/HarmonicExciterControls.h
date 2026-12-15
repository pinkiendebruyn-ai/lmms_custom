#ifndef LMMS_HARMONICEXCITER_CONTROLS_H
#define LMMS_HARMONICEXCITER_CONTROLS_H

#include "EffectControls.h"
#include "HarmonicExciterControlDialog.h"

namespace lmms
{

class HarmonicExciter;

class HarmonicExciterControls : public EffectControls
{
	Q_OBJECT
public:
	HarmonicExciterControls(HarmonicExciter* effect);
	~HarmonicExciterControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "HarmonicExciterControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::HarmonicExciterControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	HarmonicExciter* m_effect;

	FloatModel m_air_hzModel;
	FloatModel m_even_harmModel;
	FloatModel m_odd_harmModel;
	FloatModel m_sub_punchModel;
	FloatModel m_air_widthModel;
	FloatModel m_mixModel;

	friend class gui::HarmonicExciterControlDialog;
	friend class HarmonicExciter;
};

} // namespace lmms

#endif // LMMS_HarmonicExciter_CONTROLS_H
