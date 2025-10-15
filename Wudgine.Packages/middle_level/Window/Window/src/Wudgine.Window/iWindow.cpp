#include "Wudgine.Window/iWindow.hpp"

using namespace Wudgine::Window;

iWindow::~iWindow() {
    // Тело деструктора может быть пустым.
    // Его явное определение необходимо для vtable.
}

void iWindow::Show() {}
void iWindow::Hide() {}
void iWindow::PollEvents() {}
bool iWindow::ShouldClose() {return true;}
void* iWindow::GetNativeHandle() {return nullptr;}
