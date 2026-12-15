#ifndef LMMS_RavePump_CONTROLS_H
#define LMMS_RavePump_CONTROLS_H

#include "EffectControls.h"
#include "RavePumpControlDialog.h"

namespace lmms
{

class RavePumpEffect;

class RavePumpControls : public EffectControls
{
	Q_OBJECT
public:
	RavePumpControls(RavePumpEffect* effect);
	~RavePumpControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "RavePumpControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::RavePumpControlDialog(this);
	}
	int controlCount() override { return 7; }

private:
	RavePumpEffect* m_effect;

	FloatModel m_depthModel;
	FloatModel m_shapeModel;
	IntModel m_sync_divModel;
	FloatModel m_attack_msModel;
	FloatModel m_release_msModel;
	IntModel m_sidechain_chModel;
	FloatModel m_mixModel;

	friend class gui::RavePumpControlDialog;
	friend class RavePumpEffect;
};

} // namespace lmms

#endif // LMMS_RavePump_CONTROLS_H
