#include "CosmicHallControlDialog.h"
#include "CosmicHallControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

CosmicHallControlDialog::CosmicHallControlDialog(CosmicHallControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Size"), this);
	knob_0->setModel(&controls->m_sizeModel);
	knob_0->setHintText(tr("Size"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Decay (s)"), this);
	knob_1->setModel(&controls->m_decayModel);
	knob_1->setHintText(tr("Decay (s)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Shimmer"), this);
	knob_2->setModel(&controls->m_shimmerModel);
	knob_2->setHintText(tr("Shimmer"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Shimmer Pitch"), this);
	knob_3->setModel(&controls->m_shimmer_pitchModel);
	knob_3->setHintText(tr("Shimmer Pitch"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Predelay (s)"), this);
	knob_4->setModel(&controls->m_predelayModel);
	knob_4->setHintText(tr("Predelay (s)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Damp"), this);
	knob_5->setModel(&controls->m_dampModel);
	knob_5->setHintText(tr("Damp"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Freeze"), this);
	knob_6->setModel(&controls->m_freezeModel);
	knob_6->setHintText(tr("Freeze"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_7->setModel(&controls->m_mixModel);
	knob_7->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
