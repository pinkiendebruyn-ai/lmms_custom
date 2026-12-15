#include "SubTightenerControlDialog.h"
#include "SubTightenerControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

SubTightenerControlDialog::SubTightenerControlDialog(SubTightenerControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Mono Hz"), this);
	knob_0->setModel(&controls->m_mono_hzModel);
	knob_0->setHintText(tr("Mono Hz"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Punch"), this);
	knob_1->setModel(&controls->m_punchModel);
	knob_1->setHintText(tr("Punch"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Mud Cut"), this);
	knob_2->setModel(&controls->m_mud_cutModel);
	knob_2->setHintText(tr("Mud Cut"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_3->setModel(&controls->m_mixModel);
	knob_3->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
