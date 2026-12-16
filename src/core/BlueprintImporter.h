#ifndef LMMS_BLUEPRINT_IMPORTER_H
#define LMMS_BLUEPRINT_IMPORTER_H

#include <QString>

namespace lmms
{

class BlueprintImporter
{
public:
	static void importFile(const QString& filePath);
};

} // namespace lmms

#endif // LMMS_BLUEPRINT_IMPORTER_H
