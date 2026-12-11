#ifndef LMMS_GUI_RAVEPUMP_CONTROL_DIALOG_H
#define LMMS_GUI_RAVEPUMP_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class RavePumpControls;

namespace gui
{

class RavePumpControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	RavePumpControlDialog(RavePumpControls* controls);
	~RavePumpControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_RAVEPUMP_CONTROL_DIALOG_H
