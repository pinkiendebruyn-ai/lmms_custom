#ifndef LMMS_TransientShaper_CONTROLS_H
#define LMMS_TransientShaper_CONTROLS_H

#include "EffectControls.h"
#include "TransientShaperControlDialog.h"

namespace lmms
{

class TransientShaperEffect;

class TransientShaperControls : public EffectControls
{
	Q_OBJECT
public:
	TransientShaperControls(TransientShaperEffect* effect);
	~TransientShaperControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "TransientShaperControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::TransientShaperControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	TransientShaperEffect* m_effect;

	FloatModel m_attackModel;
	FloatModel m_sustainModel;
	FloatModel m_sensitivityModel;
	BoolModel m_soft_clipModel;
	FloatModel m_out_gainModel;
	FloatModel m_mixModel;

	friend class gui::TransientShaperControlDialog;
	friend class TransientShaperEffect;
};

} // namespace lmms

#endif // LMMS_TransientShaper_CONTROLS_H
