#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "TapeDelayControlDialog.h"

namespace lmms
{

class TapeDelay;

class TapeDelayControls : public EffectControls
{
	Q_OBJECT
public:
	TapeDelayControls(TapeDelay* effect);
	~TapeDelayControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "TapeDelayControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::TapeDelayControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	TapeDelay* m_effect;
	FloatModel m_mixModel;

	friend class gui::TapeDelayControlDialog;
	friend class TapeDelay;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
