#include "resource/DarkStyle.h"
#include "core/FilamentApp.h"
#include "core/log.h"
#include <QApplication>
#include <QFileInfo>
#include <QFontDatabase>
#include <editor/editor.h>

int main(int argc, char* argv[])
{
	QApplication app(argc, argv);
	app.setStyle(new DarkStyle);
	const int font_id = QFontDatabase::addApplicationFont(
		":/darkstyle/Ubuntu-R.ttf");
	QFont font(QFontDatabase::applicationFontFamilies(font_id).at(0));
	font.setPointSize(9);
	MOON::Log::Init();
	CORE_INFO("start ");
	CORE_INFO("Init Geometry Types");
	
	QApplication::setFont(font);
	if (argc > 1) {
		const QString scenePath = QString::fromLocal8Bit(argv[1]);
		if (QFileInfo::exists(scenePath)) {
			CORE_INFO("pending scene: {}", scenePath.toLocal8Bit().constData());
			MOON::FilamentApp::instance().loadScene(scenePath);
		}
	}
	MOON::Editor editor;
	editor.setWindowTitle("Qt-Filament Material Preview");
	editor.resize(1920, 1080);
	editor.show();
	int res = QApplication::exec();
	MOON::Log::Shutdown();
	return 0;
}




