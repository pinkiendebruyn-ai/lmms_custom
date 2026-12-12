#ifndef LMMS_GUI_RAVEPUMP_CONTROL_DIALOG_H
#define LMMS_GUI_RAVEPUMP_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class TransientShaperControls;

namespace gui
{

class TransientShaperControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	TransientShaperControlDialog(TransientShaperControls* controls);
	~TransientShaperControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_RAVEPUMP_CONTROL_DIALOG_H
