#ifndef LMMS_GlitchTape_CONTROL_DIALOG_H
#define LMMS_GlitchTape_CONTROL_DIALOG_H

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

#endif // LMMS_GlitchTape_CONTROL_DIALOG_H
