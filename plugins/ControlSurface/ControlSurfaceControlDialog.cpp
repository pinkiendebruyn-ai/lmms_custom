#include "ControlSurfaceControlDialog.h"
#include "ControlSurfaceControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

ControlSurfaceControlDialog::ControlSurfaceControlDialog(ControlSurfaceControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Macro 1"), this);
	knob_0->setModel(&controls->m_macro1Model);
	knob_0->setHintText(tr("Macro 1"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Macro 2"), this);
	knob_1->setModel(&controls->m_macro2Model);
	knob_1->setHintText(tr("Macro 2"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Macro 3"), this);
	knob_2->setModel(&controls->m_macro3Model);
	knob_2->setHintText(tr("Macro 3"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Macro 4"), this);
	knob_3->setModel(&controls->m_macro4Model);
	knob_3->setHintText(tr("Macro 4"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Macro 5"), this);
	knob_4->setModel(&controls->m_macro5Model);
	knob_4->setHintText(tr("Macro 5"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Macro 6"), this);
	knob_5->setModel(&controls->m_macro6Model);
	knob_5->setHintText(tr("Macro 6"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Macro 7"), this);
	knob_6->setModel(&controls->m_macro7Model);
	knob_6->setHintText(tr("Macro 7"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Macro 8"), this);
	knob_7->setModel(&controls->m_macro8Model);
	knob_7->setHintText(tr("Macro 8"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	auto knob_8 = new Knob(KnobType::Bright26, tr("XY X"), this);
	knob_8->setModel(&controls->m_xy_xModel);
	knob_8->setHintText(tr("XY X"), "%");
	gridLayout->addWidget(knob_8, 2, 0, Qt::AlignHCenter);
	auto knob_9 = new Knob(KnobType::Bright26, tr("XY Y"), this);
	knob_9->setModel(&controls->m_xy_yModel);
	knob_9->setHintText(tr("XY Y"), "%");
	gridLayout->addWidget(knob_9, 2, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
