#include "ModRackControlDialog.h"
#include "ModRackControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

ModRackControlDialog::ModRackControlDialog(ModRackControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob->setModel(&controls->m_mixModel);
	knob->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob, 0, 0, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
