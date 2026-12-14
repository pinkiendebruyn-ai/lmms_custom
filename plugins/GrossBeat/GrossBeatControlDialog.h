#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class GrossBeatControls;

namespace gui
{

class GrossBeatControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	GrossBeatControlDialog(GrossBeatControls* controls);
	~GrossBeatControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
