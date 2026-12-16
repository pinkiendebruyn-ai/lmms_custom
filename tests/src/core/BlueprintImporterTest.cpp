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
#include "Note.h"

#include "BlueprintImporter.h"

using namespace lmms;

namespace {
const QString kBlueprintJson = QStringLiteral(
	"{\n"
	"  \"meta\": {\"bpm\": 170, \"root_key\": \"F\", \"default_scale\": \"Dorian\", \"total_bars\": 64},\n"
	"  \"channels\": [\n"
	"    {\"id\": \"ch_melody\", \"plugin\": \"acidshaper\", \"midi_channel\": 0, \"init_patch\": {\"cutoff\": 1200.0, \"res\": 0.75, \"drive\": 0.4, \"env_amt\": 1.2}, \"fx_chain\": []}\n"
	"  ],\n"
	"  \"pattern_bank\": {\n"
	"    \"motif_0_hook\": {\"length_steps\": 16, \"steps\": [{\"step\": 0, \"pitch\": 60, \"dur_steps\": 1, \"vel\": 100, \"slide\": true, \"sub_divisions\": 1, \"active\": true}]}\n"
	"  },\n"
	"  \"timeline\": [\n"
	"    {\"bar\": 1, \"section\": \"Intro\", \"key_shift\": 2, \"channels\": {\"ch_melody\": \"motif_0_hook\"}, \"automation\": [{\"channel\": \"ch_melody\", \"param\": \"cutoff\", \"curve\": \"exp\", \"from\": 200.0, \"to\": 4500.0}]}\n"
	"  ]\n"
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

	void testImportBlueprint()
	{
		QTemporaryFile file;
		file.open();
		file.write(kBlueprintJson.toUtf8());
		file.flush();
		BlueprintImporter::importFile(file.fileName());

		Song* song = Engine::getSong();
		QVERIFY(song != nullptr);

		QCOMPARE(song->tempoModel().value(), 170);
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
		int noteCount = 0;
		int noteKey = -1;
		for (Clip* c : it->getClips()) {
			MidiClip* mc = dynamic_cast<MidiClip*>(c);
			QVERIFY(mc != nullptr);
			++clipCount;
			QCOMPARE(mc->notes().size(), 1);
			++noteCount;
			if (!mc->notes().empty()) {
				noteKey = mc->notes().front()->key();
			}
		}
		QCOMPARE(clipCount, 1);
		QCOMPARE(noteCount, 1);
		QCOMPARE(noteKey, 62);
	}
};

QTEST_GUILESS_MAIN(BlueprintImporterTest)
#include "BlueprintImporterTest.moc"
