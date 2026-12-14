#ifndef LMMS_FACTORY_PRESET_BANK_H
#define LMMS_FACTORY_PRESET_BANK_H

#include <QMap>
#include <QString>
#include <QVector>

namespace lmms
{
struct FactoryPreset
{
	QString name;
	QString category;
	QMap<QString, float> normalizedParams;
};

class FactoryPresetBank
{
public:
	static QVector<FactoryPreset> presetsForPlugin(const QString& pluginDisplayName);
	static void applyPresetToObject(QObject* rootControlsOrInstrument, const FactoryPreset& preset);
	static void randomizeSubtle(QObject* rootControlsOrInstrument, float amount = 0.12f);
};
}
#endif
