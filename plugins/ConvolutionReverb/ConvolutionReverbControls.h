#ifndef LMMS_ConvolutionReverb_CONTROLS_H
#define LMMS_ConvolutionReverb_CONTROLS_H

#include "EffectControls.h"
#include "ConvolutionReverbControlDialog.h"

namespace lmms
{

class ConvolutionReverbEffect;

class ConvolutionReverbControls : public EffectControls
{
	Q_OBJECT
public:
	ConvolutionReverbControls(ConvolutionReverbEffect* effect);
	~ConvolutionReverbControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ConvolutionReverbControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ConvolutionReverbControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	ConvolutionReverbEffect* m_effect;

	IntModel m_modeModel;
	FloatModel m_decayModel;
	FloatModel m_predelayModel;
	FloatModel m_dampModel;
	FloatModel m_widthModel;
	FloatModel m_mixModel;

	friend class gui::ConvolutionReverbControlDialog;
	friend class ConvolutionReverbEffect;
};

} // namespace lmms

#endif // LMMS_ConvolutionReverb_CONTROLS_H
