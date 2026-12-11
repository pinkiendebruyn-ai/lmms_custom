#ifndef LMMS_GUI_MASTERSTRIP_CONTROL_DIALOG_H
#define LMMS_GUI_MASTERSTRIP_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class MasterStripControls;

namespace gui
{

class MasterStripControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	MasterStripControlDialog(MasterStripControls* controls);
	~MasterStripControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_MASTERSTRIP_CONTROL_DIALOG_H
