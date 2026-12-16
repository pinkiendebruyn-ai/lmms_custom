/*
 * BlueprintImporterTest.cpp - unit test for the Native JSON Blueprint Importer
 */

#include <QtTest>
#include <QTemporaryFile>
#include <QString>

#include "Engine.h"
#include "Song.h"
#include "Track.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Clip.h"

#include "BlueprintImporter.h"

using namespace lmms;

namespace {
const QString kBlueprintJson = QStringLiteral(
	"{\n"
	"  \"meta\": {\"bpm\": 140},\n"
	"  \"channels\": [\n"
	"    {\"id\": \"ch_melody\", \"plugin\": \"acidshaper\", \"midi_channel\": 0, \"init_patch\": {\"volume\": 0.5}}\n"
	"  ],\n"
	"  \"timeline\": {\n"
	"    \"total_bars\": 32,\n"
	"    \"markers\": [{\"name\": \"Intro\", \"bar\": 1}],\n"
	"    \"patterns\": [\n"
	"      {\"channel\": \"ch_melody\", \"notes\": [{\"bar\": 1, \"step\": 0, \"pitch\": 60, \"velocity\": 100, \"length\": 1}]}\n"
	"    ]\n"
	"  },\n"
	"  \"automation\": {}\n"
	"}");
}

class BlueprintImporterTest : public QObject
{
	Q_OBJECT

private slots:
	void initTestCase()
	{
		Engine::init(true);
	}

	void cleanupTestCase()
	{
		Engine::destroy();
	}

	void testImportBlueprint()
	{
		QTemporaryFile file;
		file.open();
		file.write(kBlueprintJson.toUtf8());
		file.flush();
		BlueprintImporter::importFile(file.fileName());

		Song* song = Engine::getSong();
		QVERIFY(song != nullptr);

		QCOMPARE(song->tempoModel().value(), 140);
		QCOMPARE(song->getTimeSigModel().getNumerator(), 4);
		QCOMPARE(song->getTimeSigModel().getDenominator(), 4);

		Track* target = nullptr;
		for (Track* t : song->tracks()) {
			if (t->name() == "ch_melody") {
				target = t;
			}
		}
		QVERIFY(target != nullptr);
		InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(target);
		QVERIFY(it != nullptr);

		int clipCount = 0;
		for (Clip* c : it->getClips()) {
			MidiClip* mc = dynamic_cast<MidiClip*>(c);
			QVERIFY(mc != nullptr);
			++clipCount;
			QCOMPARE(mc->notes().size(), 1);
		}
		QCOMPARE(clipCount, 1);
	}
};

QTEST_GUILESS_MAIN(BlueprintImporterTest)
#include "BlueprintImporterTest.moc"
