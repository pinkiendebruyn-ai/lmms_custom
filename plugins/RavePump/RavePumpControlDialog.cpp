#include "RavePumpControlDialog.h"
#include "RavePumpControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

RavePumpControlDialog::RavePumpControlDialog(RavePumpControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Depth"), this);
	knob_0->setModel(&controls->m_depthModel);
	knob_0->setHintText(tr("Depth"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Shape"), this);
	knob_1->setModel(&controls->m_shapeModel);
	knob_1->setHintText(tr("Shape"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Sync Div"), this);
	knob_2->setModel(&controls->m_sync_divModel);
	knob_2->setHintText(tr("Sync Div"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Attack (ms)"), this);
	knob_3->setModel(&controls->m_attack_msModel);
	knob_3->setHintText(tr("Attack (ms)"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Release (ms)"), this);
	knob_4->setModel(&controls->m_release_msModel);
	knob_4->setHintText(tr("Release (ms)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Sidechain Ch"), this);
	knob_5->setModel(&controls->m_sidechain_chModel);
	knob_5->setHintText(tr("Sidechain Ch"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_6->setModel(&controls->m_mixModel);
	knob_6->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
