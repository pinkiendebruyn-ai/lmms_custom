#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class GlitchTapeControls;

namespace gui
{

class GlitchTapeControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	GlitchTapeControlDialog(GlitchTapeControls* controls);
	~GlitchTapeControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
