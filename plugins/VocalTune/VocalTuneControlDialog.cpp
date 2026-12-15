#include "VocalTuneControlDialog.h"
#include "VocalTuneControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

VocalTuneControlDialog::VocalTuneControlDialog(VocalTuneControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Root Key"), this);
	knob_0->setModel(&controls->m_root_keyModel);
	knob_0->setHintText(tr("Root Key"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Scale"), this);
	knob_1->setModel(&controls->m_scaleModel);
	knob_1->setHintText(tr("Scale"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Retune (ms)"), this);
	knob_2->setModel(&controls->m_retune_msModel);
	knob_2->setHintText(tr("Retune (ms)"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Correction"), this);
	knob_3->setModel(&controls->m_correctionModel);
	knob_3->setHintText(tr("Correction"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Formant Shift"), this);
	knob_4->setModel(&controls->m_formant_stModel);
	knob_4->setHintText(tr("Formant Shift"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
