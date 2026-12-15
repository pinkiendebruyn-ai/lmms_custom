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
	auto knob_0 = new Knob(KnobType::Bright26, tr("Attack (ms)"), this);
	knob_0->setModel(&controls->m_attackModel);
	knob_0->setHintText(tr("Attack (ms)"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Sustain (ms)"), this);
	knob_1->setModel(&controls->m_sustainModel);
	knob_1->setHintText(tr("Sustain (ms)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Sensitivity"), this);
	knob_2->setModel(&controls->m_sensitivityModel);
	knob_2->setHintText(tr("Sensitivity"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Soft Clip"), this);
	knob_3->setModel(&controls->m_soft_clipModel);
	knob_3->setHintText(tr("Soft Clip"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Out Gain"), this);
	knob_4->setModel(&controls->m_out_gainModel);
	knob_4->setHintText(tr("Out Gain"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
