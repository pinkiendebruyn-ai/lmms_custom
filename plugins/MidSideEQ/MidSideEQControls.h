#ifndef LMMS_TAPEDELAY_CONTROLS_H
#define LMMS_TAPEDELAY_CONTROLS_H

#include "EffectControls.h"
#include "MidSideEQControlDialog.h"

namespace lmms
{

class MidSideEQ;

class MidSideEQControls : public EffectControls
{
	Q_OBJECT
public:
	MidSideEQControls(MidSideEQ* effect);
	~MidSideEQControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "MidSideEQControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::MidSideEQControlDialog(this);
	}
	int controlCount() override { return 1; }

private:
	MidSideEQ* m_effect;
	FloatModel m_mixModel;

	friend class gui::MidSideEQControlDialog;
	friend class MidSideEQ;
};

} // namespace lmms

#endif // LMMS_TAPEDELAY_CONTROLS_H
