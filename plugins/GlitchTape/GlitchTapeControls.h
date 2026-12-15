#ifndef LMMS_GlitchTape_CONTROLS_H
#define LMMS_GlitchTape_CONTROLS_H

#include "EffectControls.h"
#include "GlitchTapeControlDialog.h"

namespace lmms
{

class GlitchTape;

class GlitchTapeControls : public EffectControls
{
	Q_OBJECT
public:
	GlitchTapeControls(GlitchTape* effect);
	~GlitchTapeControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "GlitchTapeControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::GlitchTapeControlDialog(this);
	}
	int controlCount() override { return 7; }

private:
	GlitchTape* m_effect;

	FloatModel m_rateModel;
	FloatModel m_brakeModel;
	FloatModel m_brake_speedModel;
	FloatModel m_crushModel;
	FloatModel m_wowModel;
	FloatModel m_flutterModel;
	FloatModel m_mixModel;

	friend class gui::GlitchTapeControlDialog;
	friend class GlitchTape;
};

} // namespace lmms

#endif // LMMS_GlitchTape_CONTROLS_H
