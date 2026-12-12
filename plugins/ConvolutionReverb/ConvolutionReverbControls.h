#ifndef LMMS_SUBTIGHTENER_CONTROLS_H
#define LMMS_SUBTIGHTENER_CONTROLS_H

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
	int controlCount() override { return 1; }

private:
	ConvolutionReverbEffect* m_effect;
	FloatModel m_amountModel;

	friend class gui::ConvolutionReverbControlDialog;
	friend class ConvolutionReverbEffect;
};

} // namespace lmms

#endif // LMMS_SUBTIGHTENER_CONTROLS_H
