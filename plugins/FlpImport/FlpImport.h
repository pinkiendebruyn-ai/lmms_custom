#ifndef _FLP_IMPORT_H
#define _FLP_IMPORT_H

#include <QString>
#include "ImportFilter.h"

namespace lmms
{

namespace gui
{
class PluginView;
} // namespace gui


class FlpImport : public ImportFilter
{
	Q_OBJECT
public:
	FlpImport(const QString& file);
	~FlpImport() override = default;
	gui::PluginView* instantiateView(QWidget*) override { return nullptr; }

private:
	bool tryImport(TrackContainer* tc) override;
	bool readEvents(TrackContainer* tc);
	void error();

	inline std::int32_t read32LE()
	{
		std::int32_t value = readByte();
		value |= readByte() << 8;
		value |= readByte() << 16;
		value |= readByte() << 24;
		return value;
	}
	inline int read16LE()
	{
		int value = readByte();
		value |= readByte() << 8;
		return value;
	}
	inline void skip(std::int32_t num_bytes) { while (num_bytes-- > 0) { readByte(); } }
};

} // namespace lmms

#endif
