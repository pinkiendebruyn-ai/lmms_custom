#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class ScriptLabControls;

namespace gui
{

class ScriptLabControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	ScriptLabControlDialog(ScriptLabControls* controls);
	~ScriptLabControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
