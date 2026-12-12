#include "TransientShaperControlDialog.h"
#include "TransientShaperControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>


namespace lmms::gui
{

TransientShaperControlDialog::TransientShaperControlDialog(TransientShaperControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob = new Knob(KnobType::Bright26, tr("Amount"), this);
	knob->setModel(&controls->m_amountModel);
	knob->setHintText(tr("Amount"), "%");
	gridLayout->addWidget(knob, 0, 0, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
