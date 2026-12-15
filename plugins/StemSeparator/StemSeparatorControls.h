#ifndef LMMS_StemSeparator_CONTROLS_H
#define LMMS_StemSeparator_CONTROLS_H

#include "EffectControls.h"
#include "StemSeparatorControlDialog.h"

namespace lmms
{

class StemSeparator;

class StemSeparatorControls : public EffectControls
{
	Q_OBJECT
public:
	StemSeparatorControls(StemSeparator* effect);
	~StemSeparatorControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "StemSeparatorControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::StemSeparatorControlDialog(this);
	}
	int controlCount() override { return 6; }

private:
	StemSeparator* m_effect;

	FloatModel m_bass_gainModel;
	FloatModel m_vocal_gainModel;
	FloatModel m_drums_gainModel;
	FloatModel m_other_gainModel;
	FloatModel m_xover_hzModel;
	FloatModel m_mixModel;

	friend class gui::StemSeparatorControlDialog;
	friend class StemSeparator;
};

} // namespace lmms

#endif // LMMS_StemSeparator_CONTROLS_H
