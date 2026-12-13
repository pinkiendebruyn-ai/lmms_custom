#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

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
	int controlCount() override { return 1; }

private:
	HarmonicExciter* m_effect;
	FloatModel m_mixModel;

	friend class gui::HarmonicExciterControlDialog;
	friend class HarmonicExciter;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
