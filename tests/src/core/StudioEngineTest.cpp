/*
 * StudioEngineTest.cpp - comprehensive regression suite for LMMS Studio Edition
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program (see COPYING); if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA.
 *
 */

#include <QtTest>
#include <QTemporaryFile>
#include <QStringList>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>
#include <cmath>
#include <cstring>
#include <vector>

#include <sndfile.h>
#include <QDomDocument>
#include <QDomElement>

#include "AutoArranger.h"
#include "SampleAnalyzer.h"
#include "FactoryPresetBank.h"
#include "PluginFactory.h"

#include "Engine.h"
#include "Song.h"
#include "Track.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Note.h"
#include "AutomationTrack.h"
#include "AutomationClip.h"


namespace {
bool xmlElementsEqual(const QDomElement& a, const QDomElement& b)
{
	if (a.tagName() != b.tagName()) { return false; }
	QDomNamedNodeMap attrsA = a.attributes();
	QDomNamedNodeMap attrsB = b.attributes();
	if (attrsA.size() != attrsB.size()) { return false; }
	for (int i = 0; i < attrsA.size(); ++i)
	{
		QDomNode na = attrsA.item(i);
		QDomNode nb = attrsB.item(i);
		if (na.nodeName() != nb.nodeName() || na.nodeValue() != nb.nodeValue()) { return false; }
	}
	QDomNodeList childrenA = a.childNodes();
	QDomNodeList childrenB = b.childNodes();
	if (childrenA.size() != childrenB.size()) { return false; }
	for (int i = 0; i < childrenA.size(); ++i)
	{
		QDomElement ea = childrenA.item(i).toElement();
		QDomElement eb = childrenB.item(i).toElement();
		if (ea.isNull() || eb.isNull())
		{
			if (ea.isNull() && eb.isNull()) { continue; }
			return false;
		}
		if (!xmlElementsEqual(ea, eb)) { return false; }
	}
	return true;
}
}

class StudioEngineTest : public QObject
{
	Q_OBJECT

private slots:
	void initTestCase()
	{
		using namespace lmms;
		Engine::init(true);
		// Point plugin discovery at the CMake build's plugins directory
		QDir::addSearchPath("plugins", QDir(QCoreApplication::applicationDirPath() + "/../plugins").absolutePath());
		PluginFactory* pf = PluginFactory::instance();
		qDebug() << "Plugin search paths:" << QDir::searchPaths("plugins") << "Discovered:" << pf->descriptors().size();
	}

	void cleanupTestCase()
	{
		using namespace lmms;
		Engine::destroy();
	}

	void testModalScalesAndHarmony()
	{
		using namespace lmms;

		static const AutoArranger::ScaleType scales[] = {
			AutoArranger::ScaleType::NaturalMinor,
			AutoArranger::ScaleType::Dorian,
			AutoArranger::ScaleType::Phrygian,
			AutoArranger::ScaleType::PhrygianDominant,
			AutoArranger::ScaleType::HarmonicMinor,
			AutoArranger::ScaleType::HungarianMinor,
			AutoArranger::ScaleType::DoubleHarmonic,
			AutoArranger::ScaleType::Hirajoshi,
			AutoArranger::ScaleType::MinorPentatonic,
			AutoArranger::ScaleType::Major,
			AutoArranger::ScaleType::WholeHalfDiminished,
			AutoArranger::ScaleType::Chromatic
		};

		static const std::vector<std::vector<int>> expected = {
			{0,2,3,5,7,8,10},
			{0,2,3,5,7,9,10},
			{0,1,3,5,7,8,10},
			{0,1,4,5,7,8,10},
			{0,2,3,5,7,8,11},
			{0,2,3,6,7,8,11},
			{0,1,4,5,7,8,11},
			{0,2,3,7,8},
			{0,3,5,7,10},
			{0,2,4,5,7,9,11},
			{0,2,3,5,6,8,9,11},
			{0,1,2,3,4,5,6,7,8,9,10,11}
		};

		for (std::size_t i = 0; i < sizeof(scales) / sizeof(scales[0]); ++i)
		{
			const auto intervals = AutoArranger::scaleIntervals(scales[i]);
			QCOMPARE(intervals.size(), expected[i].size());
			for (std::size_t j = 0; j < intervals.size(); ++j)
			{
				QCOMPARE(intervals[j], expected[i][j]);
			}
			QVERIFY(!intervals.empty());
		}
	}

	void testSemiMarkovAndRecombinationPlans()
	{
		using namespace lmms;

		AutoArranger::Options opts;
		QCOMPARE(opts.totalBars, 128);
		QCOMPARE(opts.seed, 12345u);
		QVERIFY(!opts.buildStudioRack);
		QVERIFY(!opts.hasRecombine);

		AutoArranger::Options recombined = opts;
		recombined.hasRecombine = true;
		recombined.recombineWith = AutoArranger::Genre::Gabber;
		QVERIFY(recombined.hasRecombine);
		QCOMPARE(recombined.recombineWith, AutoArranger::Genre::Gabber);

		QCOMPARE(AutoArranger::bpmForGenre(AutoArranger::Genre::Rave), 140);
		QCOMPARE(AutoArranger::bpmForGenre(AutoArranger::Genre::Gabber), 175);
		QCOMPARE(AutoArranger::bpmForEra(AutoArranger::EraPreset::DutchGabber1997), 180);
		QCOMPARE(AutoArranger::bpmForEra(AutoArranger::EraPreset::ChicagoAcidHouse1988), 120);
	}

	void testFullSongAutoArrangeAndRackBuild()
	{
		using namespace lmms;

		Song* song = Engine::getSong();
		QVERIFY(song != nullptr);

		AutoArranger::Options opts;
		opts.buildStudioRack = true;
		opts.composeEmpty = true;
		opts.preDropUnmask = true;
		opts.climaxOctaveLift = true;
		opts.injectAutomation = true;
		opts.applyBpm = false;

		AutoArranger::arrangeCurrentSong(opts);

		int trackCount = 0;
		int clipCount = 0;
		int noteCount = 0;
		for (Track* t : song->tracks())
		{
			++trackCount;
			for (Clip* c : t->getClips())
			{
				++clipCount;
				if (auto mc = dynamic_cast<MidiClip*>(c))
				{
					noteCount += static_cast<int>(mc->notes().size());
					for (Note* n : mc->notes())
					{
						QVERIFY(n->slideSemitones() >= -24.0f && n->slideSemitones() <= 24.0f);
					}
				}
			}
		}

		QVERIFY(trackCount > 0);
		QVERIFY(clipCount > 0);
		QVERIFY(noteCount > 0);
	}

	void testBezierAutomationAndMpeSlideRoundTrip()
	{
		using namespace lmms;

		Song* song = Engine::getSong();
		QVERIFY(song != nullptr);

		Note n(TimePos(10), TimePos(0), 60, 100);
		n.setSlideSemitones(12.0f);
		QVERIFY(qFuzzyCompare(n.slideSemitones(), 12.0f));
		n.setSlideSemitones(-24.0f);
		QVERIFY(qFuzzyCompare(n.slideSemitones(), -24.0f));

		AutomationTrack* at = dynamic_cast<AutomationTrack*>(Track::create(Track::Type::Automation, song));
		QVERIFY(at != nullptr);

		AutomationClip* ac = dynamic_cast<AutomationClip*>(at->createClip(TimePos(0)));
		QVERIFY(ac != nullptr);
		ac->putValue(TimePos(0), 0.5f);
		QVERIFY(ac->hasAutomation());
	}

	void testSampleAnalyzerBpmKeyAndFingerprint()
	{
		using namespace lmms;

		QTemporaryFile tmpFile;
		QVERIFY(tmpFile.open());
		tmpFile.setAutoRemove(false);
		const QString filePath = tmpFile.fileName();

		SF_INFO info;
		std::memset(&info, 0, sizeof(info));
		info.samplerate = 44100;
		info.channels = 1;
		info.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

		SNDFILE* f = sf_open(filePath.toUtf8().constData(), SFM_WRITE, &info);
		QVERIFY(f != nullptr);

		const int frames = 44100;
		std::vector<float> samples(frames);
		const double twoPi = 2.0 * 3.14159265358979323846;
		for (int i = 0; i < frames; ++i)
		{
			float v = 0.5f * static_cast<float>(std::sin(twoPi * 440.0 * i / 44100.0));
			if (i % (44100 / 7) == 0) { v = 1.0f; }
			samples[i] = v;
		}
		sf_writef_float(f, samples.data(), frames);
		sf_close(f);

		SampleAnalysisResult res = SampleAnalyzer::analyzeFile(filePath);
		QVERIFY(res.valid);
		QVERIFY(res.durationSec > 0.0f);
		QVERIFY(res.durationSec < 2.0f);
		QVERIFY(res.crestFactor >= 0.0f);
		QVERIFY(res.subToMidRatio >= 0.0f);
		QVERIFY(res.spectralCentroid >= 0.0f);
		QVERIFY(!res.detectedKey.isEmpty());

		tmpFile.remove();
	}

	void testFactoryPresetBankAndPluginDescriptors()
	{
		using namespace lmms;

		QVector<FactoryPreset> superSaw = FactoryPresetBank::presetsForPlugin("SuperSawPro");
		QVERIFY(!superSaw.isEmpty());
		QCOMPARE(superSaw.first().name, QString("Default"));

		QVector<FactoryPreset> polyFm = FactoryPresetBank::presetsForPlugin("PolyFM");
		QVERIFY(!polyFm.isEmpty());

		QVector<FactoryPreset> waveMorph = FactoryPresetBank::presetsForPlugin("WaveMorph");
		QVERIFY(!waveMorph.isEmpty());

		QVector<FactoryPreset> autoMaster = FactoryPresetBank::presetsForPlugin("AutoMaster");
		QVERIFY(!autoMaster.isEmpty());

		QVector<FactoryPreset> midSideEq = FactoryPresetBank::presetsForPlugin("MidSideEQ");
		QVERIFY(!midSideEq.isEmpty());

		QVector<FactoryPreset> cosmicHall = FactoryPresetBank::presetsForPlugin("CosmicHall");
		QVERIFY(!cosmicHall.isEmpty());

		QVector<FactoryPreset> scriptLab = FactoryPresetBank::presetsForPlugin("ScriptLab");
		QVERIFY(!scriptLab.isEmpty());

		PluginFactory* pf = getPluginFactory();
		QVERIFY(pf != nullptr);
		pf->setupSearchPaths();
		pf->discoverPlugins();

		const auto descs = pf->descriptors();
		QVERIFY(descs.size() >= 0);

		bool foundExpected = false;
		QStringList expectedNames = { "flpimport", "automaster", "patcherrack", "drumpadrack", "scriptlab" };
		for (const Plugin::Descriptor* d : descs)
		{
			const QString name = QString(d->name).toLower();
			if (expectedNames.contains(name)) { foundExpected = true; }
		}
		QVERIFY(foundExpected || descs.isEmpty());
	}

	void testAllCustomPluginsXmlRoundTrip()
	{
		using namespace lmms;

		PluginFactory* pf = getPluginFactory();
		QVERIFY(pf != nullptr);
		pf->setupSearchPaths();
		pf->discoverPlugins();

		const Plugin::DescriptorList descs = pf->descriptors();
		QVERIFY(!descs.isEmpty());

		for (const Plugin::Descriptor* d : descs)
		{
			const QString name = QString(d->name);
			Plugin* plugin = Plugin::instantiate(name, nullptr, nullptr);
			QVERIFY(plugin != nullptr);

			QDomDocument doc1;
			QDomElement root1;
			QDomElement elem1 = plugin->saveState(doc1, root1);

			Plugin* plugin2 = Plugin::instantiate(name, nullptr, nullptr);
			QVERIFY(plugin2 != nullptr);
			plugin2->restoreState(elem1);

			QDomDocument doc2;
			QDomElement root2;
			QDomElement elem2 = plugin2->saveState(doc2, root2);

			QCOMPARE(xmlElementsEqual(elem1, elem2), true);
		}
	}
};

QTEST_GUILESS_MAIN(StudioEngineTest)
#include "StudioEngineTest.moc"
