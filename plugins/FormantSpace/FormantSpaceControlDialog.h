#ifndef LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H
#define LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class FormantSpaceControls;

namespace gui
{

class FormantSpaceControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	FormantSpaceControlDialog(FormantSpaceControls* controls);
	~FormantSpaceControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H
