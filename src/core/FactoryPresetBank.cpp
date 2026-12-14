#include "FactoryPresetBank.h"

#include <AutomatableModel.h>
#include "AutomatableModel.h"
#include "ComboBoxModel.h"
#include <ComboBoxModel.h>
#include <BoolModel.h>

namespace lmms
{
QVector<FactoryPreset> FactoryPresetBank::presetsForPlugin(const QString& pluginDisplayName)
{
	QVector<FactoryPreset> presets;
	FactoryPreset p; p.name = "Default"; p.category = pluginDisplayName;
	presets.append(p);
	return presets;
}

void FactoryPresetBank::applyPresetToObject(QObject* rootControlsOrInstrument, const FactoryPreset& preset)
{
	if (!rootControlsOrInstrument) { return; }
	auto models = rootControlsOrInstrument->findChildren<AutomatableModel*>();
	for (auto m : models) {
		if (preset.normalizedParams.contains(m->displayName())) {
			float v = preset.normalizedParams[m->displayName()];
			if (auto fm = dynamic_cast<FloatModel*>(m)) { fm->setValue(fm->minValue() + v * (fm->maxValue() - fm->minValue())); }
		}
	}
}

void FactoryPresetBank::randomizeSubtle(QObject* rootControlsOrInstrument, float amount)
{
	if (!rootControlsOrInstrument) { return; }
	auto models = rootControlsOrInstrument->findChildren<AutomatableModel*>();
	for (auto m : models) {
		if (auto fm = dynamic_cast<FloatModel*>(m)) {
			QString name = fm->displayName().toLower();
			if (name.contains("gain") || name.contains("vol") || name.contains("ceil")) { continue; }
			float cur = fm->value();
			float range = fm->maxValue() - fm->minValue();
			cur += ( (float)qrand() / RAND_MAX * 2.0f - 1.0f ) * amount * range;
			fm->setValue(qBound(fm->minValue(), cur, fm->maxValue()));
		}
	}
}
}
