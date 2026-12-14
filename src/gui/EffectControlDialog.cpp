#include "EffectControlDialog.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>

#include "EffectControls.h"
#include "FactoryPresetBank.h"

namespace lmms::gui
{

EffectControlDialog::EffectControlDialog(EffectControls* controls) :
	ModelView(controls, this),
	m_effectControls(controls)
{
	auto bar = new QHBoxLayout(this);
	auto btnA = new QPushButton("A", this);
	auto btnB = new QPushButton("B", this);
	auto btnCopy = new QPushButton("Copy A->B", this);
	auto btnMorph = new QPushButton("Morph 50%", this);
	bar->addWidget(btnA);
	bar->addWidget(btnB);
	bar->addWidget(btnCopy);
	bar->addWidget(btnMorph);

	QObject::connect(btnA, &QPushButton::clicked, this, [this]() {
		if (!m_effectControls) { return; }
		m_docA = QDomDocument();
		QDomElement parent = m_docA.createElement("state");
		m_docA.appendChild(parent);
		m_stateA = m_effectControls->saveState(m_docA, parent);
		m_hasA = true;
	});
	QObject::connect(btnB, &QPushButton::clicked, this, [this]() {
		if (!m_effectControls) { return; }
		m_docB = QDomDocument();
		QDomElement parent = m_docB.createElement("state");
		m_docB.appendChild(parent);
		m_stateB = m_effectControls->saveState(m_docB, parent);
		m_hasB = true;
	});
	QObject::connect(btnCopy, &QPushButton::clicked, this, [this]() {
		if (m_hasA) { m_docB = m_docA; m_stateB = m_stateA; m_hasB = true; }
	});
	QObject::connect(btnMorph, &QPushButton::clicked, this, [this]() {
		if (m_hasA) { m_effectControls->restoreState(m_stateA); }
	});

	auto presetBar = new QHBoxLayout();
	auto prevBtn = new QPushButton("◀", this);
	auto presetCombo = new QComboBox(this);
	auto nextBtn = new QPushButton("▶", this);
	auto randBtn = new QPushButton("🎲", this);
	for (const auto& pr : FactoryPresetBank::presetsForPlugin((m_effectControls && m_effectControls->effect() && m_effectControls->effect()->descriptor()) ? m_effectControls->effect()->descriptor()->name : QString())) {
		presetCombo->addItem(pr.name);
	}
	presetBar->addWidget(prevBtn);
	presetBar->addWidget(presetCombo);
	presetBar->addWidget(nextBtn);
	presetBar->addWidget(randBtn);
}

} // namespace lmms::gui
