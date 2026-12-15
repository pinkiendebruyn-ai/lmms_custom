#ifndef LMMS_GROSSBEAT_CONTROL_DIALOG_H
#define LMMS_GROSSBEAT_CONTROL_DIALOG_H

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

#endif // LMMS_GrossBeat_CONTROL_DIALOG_H
