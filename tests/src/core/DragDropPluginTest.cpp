/*
 * DragDropPluginTest.cpp - verify that the new instrument plugins appear in
 * the instrument drop-down list and can be instantiated via the drag-and-drop path.
 */

#include <QtTest>

#include "PluginFactory.h"
#include "Engine.h"
#include "Plugin.h"
#include "Instrument.h"

using namespace lmms;

class DragDropPluginTest : public QObject
{
	Q_OBJECT
private slots:
	void testNewInstrumentPluginsInInstrumentDropDown();
	void testNewInstrumentPluginViaDnDPath();
};

void DragDropPluginTest::testNewInstrumentPluginsInInstrumentDropDown()
{
	PluginFactory* pf = getPluginFactory();
	QVERIFY(pf != nullptr);
	pf->setupSearchPaths();
	pf->discoverPlugins();

	const Plugin::DescriptorList descs = pf->descriptors(Plugin::Type::Instrument);
	QVERIFY(!descs.isEmpty());

	const QStringList names = { "polyfm", "wavemorph", "drumsynthpro", "pluckstring" };
	for (const QString& n : names)
	{
		bool found = false;
		for (const Plugin::Descriptor* d : descs)
		{
			if (QString(d->name) == n)
			{
				found = true;
				break;
			}
		}
		QVERIFY(found);
	}
}

void DragDropPluginTest::testNewInstrumentPluginViaDnDPath()
{
	PluginFactory* pf = getPluginFactory();
	QVERIFY(pf != nullptr);
	pf->setupSearchPaths();
	pf->discoverPlugins();

	Plugin::Descriptor* desc = nullptr;
	const Plugin::DescriptorList descs = pf->descriptors();
	for (Plugin::Descriptor* d : descs)
	{
		if (QString(d->name) == "polyfm")
		{
			desc = d;
			break;
		}
	}
	QVERIFY(desc != nullptr);

	// Build the DnD key the way PluginBrowser does
	Plugin::Descriptor::SubPluginFeatures::Key key(desc, desc->name);
	Engine::setDndPluginKey(&key);

	// Emulate dropping the plugin onto an instrument track
	Instrument* inst = Instrument::instantiate(QString("polyfm"), nullptr, nullptr, true);
	QVERIFY(inst != nullptr);
	QVERIFY(dynamic_cast<Instrument*>(inst) != nullptr);
	QVERIFY(inst->descriptor() != nullptr);
	QCOMPARE(QString(inst->descriptor()->name), QString("polyfm"));
}

QTEST_MAIN(DragDropPluginTest)
#include "DragDropPluginTest.moc"
