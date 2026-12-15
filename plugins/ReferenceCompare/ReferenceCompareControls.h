#ifndef LMMS_REFERENCECOMPARE_CONTROLS_H
#define LMMS_REFERENCECOMPARE_CONTROLS_H

#include "EffectControls.h"
#include "ReferenceCompareControlDialog.h"

namespace lmms
{

class ReferenceCompare;

class ReferenceCompareControls : public EffectControls
{
	Q_OBJECT
public:
	ReferenceCompareControls(ReferenceCompare* effect);
	~ReferenceCompareControls() override = default;

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;
	inline QString nodeName() const override
	{
		return "ReferenceCompareControls";
	}
	gui::EffectControlDialog* createView() override
	{
		return new gui::ReferenceCompareControlDialog(this);
	}
	int controlCount() override { return 4; }

private:
	ReferenceCompare* m_effect;

	BoolModel m_listen_refModel;
	BoolModel m_auto_matchModel;
	FloatModel m_ref_trimModel;
	BoolModel m_loop_refModel;

	friend class gui::ReferenceCompareControlDialog;
	friend class ReferenceCompare;
};

} // namespace lmms

#endif // LMMS_REFERENCECOMPARE_CONTROLS_H
