#ifndef LMMS_VOCALTUNE_CONTROLS_H
#define LMMS_VOCALTUNE_CONTROLS_H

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
	int controlCount() override { return 6; }

private:
	VocalTune* m_effect;

	IntModel m_root_keyModel;
	IntModel m_scaleModel;
	FloatModel m_retune_msModel;
	FloatModel m_correctionModel;
	FloatModel m_formant_stModel;
	FloatModel m_mixModel;

	friend class gui::VocalTuneControlDialog;
	friend class VocalTune;
};

} // namespace lmms

#endif // LMMS_VocalTune_CONTROLS_H
