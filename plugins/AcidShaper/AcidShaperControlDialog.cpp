#include "AcidShaperControlDialog.h"
#include "AcidShaperControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

AcidShaperControlDialog::AcidShaperControlDialog(AcidShaperControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Drive"), this);
	knob_0->setModel(&controls->m_driveModel);
	knob_0->setHintText(tr("Drive"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Wavefold"), this);
	knob_1->setModel(&controls->m_wavefoldModel);
	knob_1->setHintText(tr("Wavefold"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Resonance Peak"), this);
	knob_2->setModel(&controls->m_res_peakModel);
	knob_2->setHintText(tr("Resonance Peak"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Cutoff (Hz)"), this);
	knob_3->setModel(&controls->m_cutoffModel);
	knob_3->setHintText(tr("Cutoff (Hz)"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_4->setModel(&controls->m_mixModel);
	knob_4->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
