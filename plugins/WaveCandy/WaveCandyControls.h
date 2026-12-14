#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "WaveCandyControlDialog.h"

namespace lmms
{

class WaveCandy;

class WaveCandyControls : public EffectControls
{
	Q_OBJECT
public:
	WaveCandyControls(WaveCandy* effect);
	~WaveCandyControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "WaveCandyControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::WaveCandyControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	WaveCandy* m_effect;
	FloatModel m_mixModel;

	friend class gui::WaveCandyControlDialog;
	friend class WaveCandy;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
