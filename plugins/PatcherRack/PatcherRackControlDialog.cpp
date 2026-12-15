#include "PatcherRackControlDialog.h"
#include "PatcherRackControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

PatcherRackControlDialog::PatcherRackControlDialog(PatcherRackControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Split Mode"), this);
	knob_0->setModel(&controls->m_split_modeModel);
	knob_0->setHintText(tr("Split Mode"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Low Xover (Hz)"), this);
	knob_1->setModel(&controls->m_low_xoverModel);
	knob_1->setHintText(tr("Low Xover (Hz)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("High Xover (Hz)"), this);
	knob_2->setModel(&controls->m_high_xoverModel);
	knob_2->setHintText(tr("High Xover (Hz)"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Path A Drive"), this);
	knob_3->setModel(&controls->m_path_a_driveModel);
	knob_3->setHintText(tr("Path A Drive"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Path A Level"), this);
	knob_4->setModel(&controls->m_path_a_lvlModel);
	knob_4->setHintText(tr("Path A Level"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Path B Drive"), this);
	knob_5->setModel(&controls->m_path_b_driveModel);
	knob_5->setHintText(tr("Path B Drive"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Path B Level"), this);
	knob_6->setModel(&controls->m_path_b_lvlModel);
	knob_6->setHintText(tr("Path B Level"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Path C Drive"), this);
	knob_7->setModel(&controls->m_path_c_driveModel);
	knob_7->setHintText(tr("Path C Drive"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	auto knob_8 = new Knob(KnobType::Bright26, tr("Path C Level"), this);
	knob_8->setModel(&controls->m_path_c_lvlModel);
	knob_8->setHintText(tr("Path C Level"), "%");
	gridLayout->addWidget(knob_8, 2, 0, Qt::AlignHCenter);
	auto knob_9 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_9->setModel(&controls->m_mixModel);
	knob_9->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_9, 2, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
