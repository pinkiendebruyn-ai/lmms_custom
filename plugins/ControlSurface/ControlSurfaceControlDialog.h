#ifndef LMMS_CONTROL_SURFACE_CONTROL_DIALOG_H
#define LMMS_CONTROL_SURFACE_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class ControlSurfaceControls;

namespace gui
{

class ControlSurfaceControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	ControlSurfaceControlDialog(ControlSurfaceControls* controls);
	~ControlSurfaceControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_CONTROL_SURFACE_CONTROL_DIALOG_H
