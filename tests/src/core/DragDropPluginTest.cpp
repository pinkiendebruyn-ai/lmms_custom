/*
 * DragDropPluginTest.cpp - verify that plugins can be instantiated via the
 * drag-and-drop path (keyFromDnd = true) for the new instrument plugins,
 * that they appear in the instrument drop-down list, and that they have views.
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
	void testNewInstrumentPluginViewsCreated();

private:
	Plugin::Descriptor* findDescriptor(const QString& name)
	{
		using namespace lmms;
		PluginFactory* pf = getPluginFactory();
		QVERIFY(pf != nullptr);
		pf->setupSearchPaths();
		pf->discoverPlugins();

		const Plugin::DescriptorList descs = pf->descriptors();
		for (Plugin::Descriptor* d : descs)
		{
			if (QString(d->name) == name)
			{
				return d;
			}
		}
		return nullptr;
	}
};

void DragDropPluginTest::testNewInstrumentPluginsInInstrumentDropDown()
{
	using namespace lmms;

	PluginFactory* pf = getPluginFactory();
	QVERIFY(pf != nullptr);
	pf->setupSearchPaths();
	pf->discoverPlugins();

	const Plugin::DescriptorList descs = pf->descriptors(Plugin::Type::Instrument);
	QVERIFY(!descs.isEmpty());

	// The new instrument plugins must be listed in the instrument drop-down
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
	using namespace lmms;

	PluginFactory* pf = getPluginFactory();
	QVERIFY(pf != nullptr);
	pf->setupSearchPaths();
	pf->discoverPlugins();

	Plugin::Descriptor* desc = findDescriptor("polyfm");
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

void DragDropPluginTest::testNewInstrumentPluginViewsCreated()
{
	using namespace lmms;

	PluginFactory* pf = getPluginFactory();
	QVERIFY(pf != nullptr);
	pf->setupSearchPaths();
	pf->discoverPlugins();

	const QStringList names = { "polyfm", "wavemorph", "drumsynthpro", "pluckstring" };
	for (const QString& n : names)
	{
		Plugin* plugin = Plugin::instantiate(n, nullptr, nullptr);
		QVERIFY(plugin != nullptr);
		gui::PluginView* view = plugin->createView(nullptr);
		QVERIFY(view != nullptr);
		delete plugin;
	}
}

QTEST_MAIN(DragDropPluginTest)
#include "DragDropPluginTest.moc"
