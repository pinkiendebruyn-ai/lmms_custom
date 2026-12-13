#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "VocalTuneControlDialog.h"

namespace lmms
{

class VocalTune;

class VocalTuneControls : public EffectControls
{
	Q_OBJECT
public:
	VocalTuneControls(VocalTune* effect);
	~VocalTuneControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "VocalTuneControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::VocalTuneControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	VocalTune* m_effect;
	FloatModel m_mixModel;

	friend class gui::VocalTuneControlDialog;
	friend class VocalTune;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
