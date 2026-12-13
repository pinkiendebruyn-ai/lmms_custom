#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "ResonanceTamerControlDialog.h"

namespace lmms
{

class ResonanceTamer;

class ResonanceTamerControls : public EffectControls
{
	Q_OBJECT
public:
	ResonanceTamerControls(ResonanceTamer* effect);
	~ResonanceTamerControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ResonanceTamerControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ResonanceTamerControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	ResonanceTamer* m_effect;
	FloatModel m_mixModel;

	friend class gui::ResonanceTamerControlDialog;
	friend class ResonanceTamer;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
