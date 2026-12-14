#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class StudioNotebookControls;

namespace gui
{

class StudioNotebookControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	StudioNotebookControlDialog(StudioNotebookControls* controls);
	~StudioNotebookControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
