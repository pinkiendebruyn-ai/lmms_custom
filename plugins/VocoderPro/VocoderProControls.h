#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "VocoderProControlDialog.h"

namespace lmms
{

class VocoderPro;

class VocoderProControls : public EffectControls
{
	Q_OBJECT
public:
	VocoderProControls(VocoderPro* effect);
	~VocoderProControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "VocoderProControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::VocoderProControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	VocoderPro* m_effect;
	FloatModel m_mixModel;

	friend class gui::VocoderProControlDialog;
	friend class VocoderPro;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
