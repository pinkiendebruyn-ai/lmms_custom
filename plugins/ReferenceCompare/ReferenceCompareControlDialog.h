#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class ReferenceCompareControls;

namespace gui
{

class ReferenceCompareControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	ReferenceCompareControlDialog(ReferenceCompareControls* controls);
	~ReferenceCompareControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
