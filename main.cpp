#include "binary_tree.h"
#include "complex_number.h"
#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/numdlg.h>
#include <wx/choicdlg.h>
#include <locale>
#include <random>
#include <chrono>
#include <sstream>
#include <exception>
#include <climits>
#include <wx/notebook.h>
#include <wx/sizer.h>
#include <cmath>

class ComplexNumberInputDialog : public wxDialog {
public:
    ComplexNumberInputDialog(wxWindow* parent) 
        : wxDialog(parent, wxID_ANY, wxT("Ввод комплексного числа")) 
    {
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        
        realCtrl = new wxTextCtrl(this, wxID_ANY);
        imagCtrl = new wxTextCtrl(this, wxID_ANY);
        
        sizer->Add(new wxStaticText(this, wxID_ANY, wxT("Действительная часть:")), 0, wxALL, 5);
        sizer->Add(realCtrl, 0, wxEXPAND | wxALL, 5);
        sizer->Add(new wxStaticText(this, wxID_ANY, wxT("Мнимая часть:")), 0, wxALL, 5);
        sizer->Add(imagCtrl, 0, wxEXPAND | wxALL, 5);
        
        wxButton* okBtn = new wxButton(this, wxID_OK, wxT("OK"));
        sizer->Add(okBtn, 0, wxALIGN_CENTER | wxALL, 5);
        
        SetSizerAndFit(sizer);
    }
    
    ComplexNumber GetValue() const 
    {
        double real, imag;
        realCtrl->GetValue().ToDouble(&real);
        imagCtrl->GetValue().ToDouble(&imag);
        return ComplexNumber(real, imag);
    }
    
private:
    wxTextCtrl* realCtrl;
    wxTextCtrl* imagCtrl;
};

template <typename T>
class TreePanel : public wxPanel 
{
public:
    TreePanel(wxWindow* parent) : wxPanel(parent), root(nullptr) 
    {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT, &TreePanel::OnPaint, this);
    }
    
    void SetTree(Node<T>* newRoot) 
    {
        root = newRoot;
        Refresh();
    }
    
    void ClearTree() 
    {
        root = nullptr;
        Refresh();
    }
    
private:
    Node<T>* root;
    
    void OnPaint(wxPaintEvent& event) 
    {
        wxAutoBufferedPaintDC dc(this);
        dc.Clear();
        
        if (root) 
        {
            DrawTree(dc, root, GetClientSize().x / 2, 30, 1);
        } 
        else 
        {
            dc.DrawText(wxT("Дерево пустое"), 10, 10);
        }
    }
    
    void DrawTree(wxDC& dc, Node<T>* node, int x, int y, int level) 
    {
        if (!node) return;
        
        int yStep = 60;
        int xStep = 200 / level;
        
        dc.SetPen(wxPen(*wxBLACK, 1));
        dc.SetBrush(wxBrush(*wxWHITE));
        
        int radius = 20;
        wxString label;
        
        if constexpr (std::is_same_v<T, ComplexNumber>) 
        {
            label = wxString::Format(wxT("%.1f%+.1fi"), node->data.getReal(), node->data.getImag());
            radius = 35;
        } 
        else if constexpr (std::is_floating_point_v<T>) 
        {
            label = wxString::Format(wxT("%.2f"), node->data);
            radius = 25;
        } 
        else 
        {
            label = wxString::Format(wxT("%d"), node->data);
        }
        
        wxSize textSize = dc.GetTextExtent(label);
        while (textSize.GetWidth() > radius * 1.8 && radius < 50) 
        {
            radius += 5;
        }
        
        if (node->left) 
        {
            double angle = atan2(y + yStep - y, (x - xStep) - x);
            int startX = x + radius * cos(angle + M_PI);
            int startY = y + radius * sin(angle + M_PI);
            int endX = (x - xStep) - radius * cos(angle);
            int endY = (y + yStep) - radius * sin(angle);
            dc.DrawLine(startX, startY, endX, endY);
            DrawTree(dc, node->left, x - xStep, y + yStep, level + 1);
        }
        
        if (node->right) 
        {
            double angle = atan2(y + yStep - y, (x + xStep) - x);
            int startX = x + radius * cos(angle + M_PI);
            int startY = y + radius * sin(angle + M_PI);
            int endX = (x + xStep) - radius * cos(angle);
            int endY = (y + yStep) - radius * sin(angle);
            dc.DrawLine(startX, startY, endX, endY);
            DrawTree(dc, node->right, x + xStep, y + yStep, level + 1);
        }
        
        dc.DrawCircle(x, y, radius);
        dc.DrawLabel(label, wxRect(x - radius, y - radius, radius * 2, radius * 2), wxALIGN_CENTER);
    }
};

class PerformanceGraph : public wxPanel {
public:
    struct PerformanceData 
    {
        long long size;
        long insertTime;
        long searchTime;
        long deleteTime;
    };
    
    PerformanceGraph(wxWindow* parent, const std::vector<PerformanceData>& data) : wxPanel(parent), performanceData(data) 
        {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT, &PerformanceGraph::OnPaint, this);
    }
    
private:
    const std::vector<PerformanceData>& performanceData;
    
    void OnPaint(wxPaintEvent& event) {
        wxAutoBufferedPaintDC dc(this);
        dc.Clear();
        
        wxSize size = GetClientSize();
        int margin = 80;
        dc.SetDeviceOrigin(margin, size.y - margin);
        dc.SetAxisOrientation(true, false);
        
        double maxX = log10(performanceData.back().size);
        double maxY = GetMaxTime();
        
        double xScale = (size.x - margin*2) / maxX;
        double yScale = (size.y - margin*2) / maxY;
        
        dc.SetPen(wxPen(*wxBLACK, 2));
        dc.DrawLine(0, 0, size.x - margin*2, 0);
        dc.DrawLine(0, 0, 0, -size.y + margin*2);
        
        dc.SetTextForeground(*wxBLACK);
        dc.DrawRotatedText(wxT("Время (сек)"), -70, -size.y/2 + margin, 90);
        
        dc.SetPen(wxPen(*wxLIGHT_GREY, 1, wxPENSTYLE_DOT));
        int ySteps = 10;
        for (int i = 1; i <= ySteps; i++) {
            double yValue = maxY * i / ySteps;
            double y = -yValue * yScale;
            dc.DrawLine(0, y, size.x - margin*2, y);
            dc.DrawText(wxString::Format(wxT("%.1f"), yValue), -margin + 45, y - 10);
        }
        
        int startPower = 2;
        int endPower = ceil(maxX);
        
        for (int i = startPower; i <= endPower; i++) {
            double x = i * xScale;
            dc.DrawLine(x, 0, x, -size.y + margin*2);
            dc.DrawText(wxString::Format(wxT("10^%d"), i), x - 15, 10);
        }
        dc.DrawText(wxT("log₁₀(Размер)"), (size.x - margin*2)/2, 33);
        
        int legendX = size.x - 200;
        int legendY = -size.y + margin + 20;
        
        dc.SetPen(wxPen(*wxBLUE, 2));
        dc.DrawLine(legendX, legendY, legendX + 50, legendY);
        dc.DrawText(wxT("Вставка"), legendX + 60, legendY - 10);
        
        dc.SetPen(wxPen(*wxRED, 2));
        dc.DrawLine(legendX, legendY + 30, legendX + 50, legendY + 30);
        dc.DrawText(wxT("Поиск"), legendX + 60, legendY + 20);
        
        dc.SetPen(wxPen(*wxGREEN, 2));
        dc.DrawLine(legendX, legendY + 60, legendX + 50, legendY + 60);
        dc.DrawText(wxT("Удаление"), legendX + 60, legendY + 50);
        
        DrawPerformanceCurve(dc, 0, *wxBLUE);
        DrawPerformanceCurve(dc, 1, *wxRED);
        DrawPerformanceCurve(dc, 2, *wxGREEN);
    }
    
    void DrawPerformanceCurve(wxDC& dc, int operationType, const wxColour& color) {
        dc.SetPen(wxPen(color, 0.5));
        dc.SetBrush(wxBrush(color));
        
        wxSize size = GetClientSize();
        int margin = 80;
        double maxX = log10(performanceData.back().size);
        double maxY = GetMaxTime();
        double xScale = (size.x - margin*2) / maxX;
        double yScale = (size.y - margin*2) / maxY;
        
        wxPoint prevPoint;
        for (size_t i = 0; i < performanceData.size(); i++) {
            double x = log10(performanceData[i].size) * xScale;
            double y = 0;
            
            switch(operationType) {
                case 0: y = -performanceData[i].insertTime / 1000.0 * yScale; break;
                case 1: y = -performanceData[i].searchTime / 1000.0 * yScale; break;
                case 2: y = -performanceData[i].deleteTime / 1000.0 * yScale; break;
            }
            
            dc.DrawCircle(x, y, 0.25);
            if (i > 0) {
                dc.DrawLine(prevPoint, wxPoint(x, y));
            }
            prevPoint = wxPoint(x, y);
        }
    }
    
    double GetMaxTime() const {
        double maxTime = 0;
        for (const auto& data : performanceData) {
            maxTime = std::max(maxTime, std::max({
                data.insertTime/1000.0, 
                data.searchTime/1000.0, 
                data.deleteTime/1000.0
            }));
        }
        return maxTime * 1.1;
    }
};

class PerformanceTestFrame : public wxFrame {
public:
    PerformanceTestFrame(wxWindow* parent) 
        : wxFrame(parent, wxID_ANY, wxT("Тестирование производительности"), wxDefaultPosition, wxSize(1000, 700)) {
        
        wxPanel* panel = new wxPanel(this, wxID_ANY);
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        
        outputText = new wxTextCtrl(panel, wxID_ANY, wxEmptyString, 
                                  wxDefaultPosition, wxDefaultSize, 
                                  wxTE_MULTILINE | wxTE_READONLY | wxTE_RICH | wxHSCROLL);
        
        wxButton* testButton = new wxButton(panel, wxID_ANY, wxT("Запустить тестирование"));
        wxButton* graphButton = new wxButton(panel, wxID_ANY, wxT("Показать график"));
        
        sizer->Add(outputText, 1, wxEXPAND | wxALL, 5);
        sizer->Add(testButton, 0, wxALIGN_CENTER | wxALL, 5);
        sizer->Add(graphButton, 0, wxALIGN_CENTER | wxALL, 5);
        
        panel->SetSizer(sizer);
        
        testButton->Bind(wxEVT_BUTTON, &PerformanceTestFrame::OnTestPerformance, this);
        graphButton->Bind(wxEVT_BUTTON, &PerformanceTestFrame::OnShowGraph, this);
    }
    
private:
    wxTextCtrl* outputText;
    std::vector<PerformanceGraph::PerformanceData> performanceData;
    
    void OnTestPerformance(wxCommandEvent& event) 
    {
        outputText->Clear();
        wxStopWatch stopwatch;
        
        long long sizes[] = {10000, 100000, 1000000, 10000000, 100000000};
        performanceData.clear();
        
        for (long long size : sizes) {
            BinaryTree<int> tree;
            std::vector<int> elements;
            elements.reserve(size);
            
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> dis(1, size * 10);
            
            for (long long j = 0; j < size; j++) {
                elements.push_back(dis(gen));
            }
            
            stopwatch.Start();
            for (long long j = 0; j < size; j++) {
                tree.insert(elements[j]);
            }
            long insertTime = stopwatch.Time();
            
            stopwatch.Start();
            for (long long j = 0; j < size; j++) {
                tree.contains(elements[j]);
            }
            long searchTime = stopwatch.Time();
            
            stopwatch.Start();
            for (long long j = 0; j < size; j++) {
                tree.remove(elements[j]);
            }
            long deleteTime = stopwatch.Time();
            
            performanceData.push_back({size, insertTime, searchTime, deleteTime});
            
            outputText->AppendText(wxString::Format(
                wxT("Размер: %lld\n")
                wxT("  Вставка: %ld мс (%.3f с)\n")
                wxT("  Поиск: %ld мс (%.3f с)\n")
                wxT("  Удаление: %ld мс (%.3f с)\n\n"),
                size, 
                insertTime, insertTime/1000.0, 
                searchTime, searchTime/1000.0,
                deleteTime, deleteTime/1000.0));
            
            wxYield();
        }
    }
    
    void OnShowGraph(wxCommandEvent& event) {
        if (performanceData.empty()) {
            wxMessageBox(wxT("Сначала выполните тестирование производительности"), 
                        wxT("Нет данных"), wxOK | wxICON_INFORMATION);
            return;
        }
        
        wxFrame* graphFrame = new wxFrame(this, wxID_ANY, wxT("График производительности"),
                                        wxDefaultPosition, wxSize(1000, 700));
        
        new PerformanceGraph(graphFrame, performanceData);
        graphFrame->Show();
    }
};

class MainFrame : public wxFrame {
public:
    MainFrame() : wxFrame(nullptr, wxID_ANY, wxT("Визуализация бинарного дерева"), wxDefaultPosition, wxSize(1000, 700)) {
        InitControls();
        SetupMenu();
        SetupLayout();
        SetCurrentType(0);
    }

private:
    enum DataType {
        TYPE_INT,
        TYPE_DOUBLE,
        TYPE_COMPLEX
    };
    
    DataType currentType;
    BinaryTree<int> intTree;
    BinaryTree<double> doubleTree;
    BinaryTree<ComplexNumber> complexTree;
    
    TreePanel<int>* intPanel;
    TreePanel<double>* doublePanel;
    TreePanel<ComplexNumber>* complexPanel;
    
    wxNotebook* notebook;
    wxTextCtrl* logText;
    wxChoice* typeChoice;
    
    wxButton* insertBtn;
    wxButton* removeBtn;
    wxButton* searchBtn;
    wxButton* clearBtn;
    wxButton* randomBtn;
    wxButton* balanceBtn;
    wxButton* mapBtn;
    wxButton* reduceBtn;
    wxButton* whereBtn;
    wxButton* subtreeBtn;
    wxButton* testBtn;
    wxButton* traversalBtn;
    wxButton* mergeBtn;

    void InitControls() {
        notebook = new wxNotebook(this, wxID_ANY);
        intPanel = new TreePanel<int>(notebook);
        doublePanel = new TreePanel<double>(notebook);
        complexPanel = new TreePanel<ComplexNumber>(notebook);
        
        notebook->AddPage(intPanel, wxT("Целые числа"));
        notebook->AddPage(doublePanel, wxT("Вещественные числа"));
        notebook->AddPage(complexPanel, wxT("Комплексные числа"));
        
        logText = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY | wxTE_RICH | wxHSCROLL);
        
        typeChoice = new wxChoice(this, wxID_ANY);
        typeChoice->Append(wxT("Целые числа"));
        typeChoice->Append(wxT("Вещественные числа"));
        typeChoice->Append(wxT("Комплексные числа"));
        typeChoice->SetSelection(0);
        
        insertBtn = new wxButton(this, wxID_ANY, wxT("Добавить элемент"));
        removeBtn = new wxButton(this, wxID_ANY, wxT("Удалить элемент"));
        searchBtn = new wxButton(this, wxID_ANY, wxT("Поиск элемента"));
        clearBtn = new wxButton(this, wxID_ANY, wxT("Очистить дерево"));
        randomBtn = new wxButton(this, wxID_ANY, wxT("Случайное заполнение"));
        balanceBtn = new wxButton(this, wxID_ANY, wxT("Балансировать дерево"));
        mapBtn = new wxButton(this, wxID_ANY, wxT("Map"));
        reduceBtn = new wxButton(this, wxID_ANY, wxT("Reduce"));
        whereBtn = new wxButton(this, wxID_ANY, wxT("Where"));
        subtreeBtn = new wxButton(this, wxID_ANY, wxT("Извлечь поддерево"));
        traversalBtn = new wxButton(this, wxID_ANY, wxT("Выбрать обход"));
        mergeBtn = new wxButton(this, wxID_ANY, wxT("Слияние деревьев"));
        testBtn = new wxButton(this, wxID_ANY, wxT("Тест производительности"));
        
        typeChoice->Bind(wxEVT_CHOICE, &MainFrame::OnTypeChange, this);
        insertBtn->Bind(wxEVT_BUTTON, &MainFrame::OnInsert, this);
        removeBtn->Bind(wxEVT_BUTTON, &MainFrame::OnRemove, this);
        searchBtn->Bind(wxEVT_BUTTON, &MainFrame::OnSearch, this);
        clearBtn->Bind(wxEVT_BUTTON, &MainFrame::OnClear, this);
        randomBtn->Bind(wxEVT_BUTTON, &MainFrame::OnRandomFill, this);
        balanceBtn->Bind(wxEVT_BUTTON, &MainFrame::OnBalance, this);
        mapBtn->Bind(wxEVT_BUTTON, &MainFrame::OnMap, this);
        reduceBtn->Bind(wxEVT_BUTTON, &MainFrame::OnReduce, this);
        whereBtn->Bind(wxEVT_BUTTON, &MainFrame::OnWhere, this);
        subtreeBtn->Bind(wxEVT_BUTTON, &MainFrame::OnExtractSubtree, this);
        traversalBtn->Bind(wxEVT_BUTTON, &MainFrame::OnTraversal, this);
        mergeBtn->Bind(wxEVT_BUTTON, &MainFrame::OnMerge, this);
        testBtn->Bind(wxEVT_BUTTON, &MainFrame::OnTest, this);
    }
    
    void SetupMenu() {
        wxMenuBar* menuBar = new wxMenuBar();
        wxMenu* fileMenu = new wxMenu();
        fileMenu->Append(wxID_EXIT, wxT("Выход"));
        menuBar->Append(fileMenu, wxT("Файл"));
        SetMenuBar(menuBar);
        Bind(wxEVT_MENU, &MainFrame::OnExit, this, wxID_EXIT);
    }
    
    void SetupLayout() {
        wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
        
        wxBoxSizer* typeSizer = new wxBoxSizer(wxHORIZONTAL);
        typeSizer->Add(new wxStaticText(this, wxID_ANY, wxT("Тип данных:")), 0, wxALIGN_CENTER | wxRIGHT, 5);
        typeSizer->Add(typeChoice, 0, wxALIGN_CENTER | wxRIGHT, 10);
        
        mainSizer->Add(typeSizer, 0, wxEXPAND | wxALL, 5);
        mainSizer->Add(notebook, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 5);
        mainSizer->Add(logText, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 5);
        
        wxBoxSizer* btnSizer1 = new wxBoxSizer(wxHORIZONTAL);
        btnSizer1->Add(insertBtn, 0, wxRIGHT, 5);
        btnSizer1->Add(removeBtn, 0, wxRIGHT, 5);
        btnSizer1->Add(searchBtn, 0, wxRIGHT, 5);
        btnSizer1->Add(clearBtn, 0, wxRIGHT, 5);
        btnSizer1->Add(randomBtn, 0);
        
        wxBoxSizer* btnSizer2 = new wxBoxSizer(wxHORIZONTAL);
        btnSizer2->Add(balanceBtn, 0, wxRIGHT, 5);
        btnSizer2->Add(mapBtn, 0, wxRIGHT, 5);
        btnSizer2->Add(reduceBtn, 0, wxRIGHT, 5);
        btnSizer2->Add(whereBtn, 0, wxRIGHT, 5);
        btnSizer2->Add(subtreeBtn, 0, wxRIGHT, 5);
        btnSizer2->Add(traversalBtn, 0, wxRIGHT, 5);
        btnSizer2->Add(mergeBtn, 0);
        btnSizer2->Add(testBtn, 0, wxRIGHT, 5);
        
        mainSizer->Add(btnSizer1, 0, wxALIGN_CENTER | wxBOTTOM, 5);
        mainSizer->Add(btnSizer2, 0, wxALIGN_CENTER | wxBOTTOM, 5);
        
        SetSizer(mainSizer);
    }
    
    void SetCurrentType(int type) {
        currentType = static_cast<DataType>(type);
        notebook->SetSelection(type);
    }
    
    void LogMessage(const wxString& message) {
        wxString convertedMessage = wxString(message.wc_str(), wxConvUTF8);
        logText->AppendText(convertedMessage + "\n");
    }

    void OnTypeChange(wxCommandEvent& event) {
        SetCurrentType(event.GetSelection());
    }
    
    void OnExit(wxCommandEvent& event) {
        Close(true);
    }
    
    void OnInsert(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: {
                    long value = wxGetNumberFromUser(wxT("Введите целое число:"), wxT("Значение:"), wxT("Добавление элемента"), 0, INT_MIN, INT_MAX, this);
                    if (value != -1) {
                        intTree.insert(static_cast<int>(value));
                        intPanel->SetTree(intTree.getRoot());
                        LogMessage(wxString::Format(wxT("Добавлено целое число: %ld"), value));
                    }
                    break;
                }
                case TYPE_DOUBLE: {
                    wxTextEntryDialog dialog(this, wxT("Введите вещественное число:"), wxT("Добавление элемента"));
                    if (dialog.ShowModal() == wxID_OK) {
                        double value;
                        if (dialog.GetValue().ToDouble(&value)) {
                            doubleTree.insert(value);
                            doublePanel->SetTree(doubleTree.getRoot());
                            LogMessage(wxString::Format(wxT("Добавлено вещественное число: %.2f"), value));
                        }
                    }
                    break;
                }
                case TYPE_COMPLEX: {
                    ComplexNumberInputDialog dialog(this);
                    if (dialog.ShowModal() == wxID_OK) {
                        ComplexNumber value = dialog.GetValue();
                        complexTree.insert(value);
                        complexPanel->SetTree(complexTree.getRoot());
                        LogMessage(wxString::Format(wxT("Добавлено комплексное число: %.1f+%.1fi"), 
                                   value.getReal(), value.getImag()));
                    }
                    break;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при вставке: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnRemove(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: {
                    long value = wxGetNumberFromUser(wxT("Введите целое число для удаления:"), wxT("Значение:"), 
                                                   wxT("Удаление элемента"), 0, INT_MIN, INT_MAX, this);
                    if (value != -1) {
                        if (intTree.contains(static_cast<int>(value))) {
                            intTree.remove(static_cast<int>(value));
                            intPanel->SetTree(intTree.getRoot());
                            LogMessage(wxString::Format(wxT("Удалено целое число: %ld"), value));
                        } else {
                            wxMessageBox(wxT("Элемент не найден"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    }
                    break;
                }
                case TYPE_DOUBLE: {
                    wxTextEntryDialog dialog(this, wxT("Введите вещественное число для удаления:"), wxT("Удаление элемента"));
                    if (dialog.ShowModal() == wxID_OK) {
                        double value;
                        if (dialog.GetValue().ToDouble(&value)) {
                            if (doubleTree.contains(value)) {
                                doubleTree.remove(value);
                                doublePanel->SetTree(doubleTree.getRoot());
                                LogMessage(wxString::Format(wxT("Удалено вещественное число: %.2f"), value));
                            } else {
                                wxMessageBox(wxT("Элемент не найден"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                            }
                        }
                    }
                    break;
                }
                case TYPE_COMPLEX: {
                    ComplexNumberInputDialog dialog(this);
                    if (dialog.ShowModal() == wxID_OK) {
                        ComplexNumber value = dialog.GetValue();
                        if (complexTree.contains(value)) {
                            complexTree.remove(value);
                            complexPanel->SetTree(complexTree.getRoot());
                            LogMessage(wxString::Format(wxT("Удалено комплексное число: %.1f+%.1fi"), 
                                       value.getReal(), value.getImag()));
                        } else {
                            wxMessageBox(wxT("Элемент не найден"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    }
                    break;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при удалении: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnSearch(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: {
                    long value = wxGetNumberFromUser(wxT("Введите целое число для поиска:"), wxT("Значение:"), 
                                                   wxT("Поиск элемента"), 0, INT_MIN, INT_MAX, this);
                    if (value != -1) {
                        bool found = intTree.contains(static_cast<int>(value));
                        LogMessage(wxString::Format(wxT("Число %ld %sнайдено в дереве"), 
                                   value, found ? "" : "не "));
                    }
                    break;
                }
                case TYPE_DOUBLE: {
                    wxTextEntryDialog dialog(this, wxT("Введите вещественное число для поиска:"), wxT("Поиск элемента"));
                    if (dialog.ShowModal() == wxID_OK) {
                        double value;
                        if (dialog.GetValue().ToDouble(&value)) {
                            bool found = doubleTree.contains(value);
                            LogMessage(wxString::Format(wxT("Число %.2f %sнайдено в дереве"), 
                                       value, found ? "" : "не "));
                        }
                    }
                    break;
                }
                case TYPE_COMPLEX: {
                    ComplexNumberInputDialog dialog(this);
                    if (dialog.ShowModal() == wxID_OK) {
                        ComplexNumber value = dialog.GetValue();
                        bool found = complexTree.contains(value);
                        LogMessage(wxString::Format(wxT("Число %.1f+%.1fi %sнайдено в дереве"), 
                                   value.getReal(), value.getImag(), found ? "" : "не "));
                    }
                    break;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при поиске: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnClear(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: 
                    intTree.clear();
                    intPanel->ClearTree();
                    break;
                case TYPE_DOUBLE:
                    doubleTree.clear();
                    doublePanel->ClearTree();
                    break;
                case TYPE_COMPLEX:
                    complexTree.clear();
                    complexPanel->ClearTree();
                    break;
            }
            LogMessage(wxT("Дерево очищено"));
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при очистке: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnRandomFill(wxCommandEvent& event) {
        long count = wxGetNumberFromUser(wxT("Введите количество элементов:"), wxT("Количество:"), wxT("Случайное заполнение"), 10, 1, 1000, this);
        if (count == -1) return;
        
        try {
            std::random_device rd;
            std::mt19937 gen(rd());
            
            switch (currentType) {
                case TYPE_INT: {
                    intTree.clear();
                    std::uniform_int_distribution<> dis(1, 1000);
                    for (long i = 0; i < count; i++) {
                        intTree.insert(dis(gen));
                    }
                    intPanel->SetTree(intTree.getRoot());
                    break;
                }
                case TYPE_DOUBLE: {
                    doubleTree.clear();
                    std::uniform_real_distribution<> dis(1.0, 1000.0);
                    for (long i = 0; i < count; i++) {
                        doubleTree.insert(dis(gen));
                    }
                    doublePanel->SetTree(doubleTree.getRoot());
                    break;
                }
                case TYPE_COMPLEX: {
                    complexTree.clear();
                    std::uniform_real_distribution<> dis(1.0, 1000.0);
                    for (long i = 0; i < count; i++) {
                        complexTree.insert(ComplexNumber(dis(gen), dis(gen)));
                    }
                    complexPanel->SetTree(complexTree.getRoot());
                    break;
                }
            }
            LogMessage(wxString::Format(wxT("Добавлено %ld случайных элементов"), count));
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при случайном заполнении: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnBalance(wxCommandEvent& event) {
        try {
            auto start = std::chrono::high_resolution_clock::now();
            
            switch (currentType) {
                case TYPE_INT: 
                    intTree.balance();
                    intPanel->SetTree(intTree.getRoot());
                    break;
                case TYPE_DOUBLE:
                    doubleTree.balance();
                    doublePanel->SetTree(doubleTree.getRoot());
                    break;
                case TYPE_COMPLEX:
                    complexTree.balance();
                    complexPanel->SetTree(complexTree.getRoot());
                    break;
            }
            
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            
            LogMessage(wxString::Format(wxT("Дерево сбалансировано за %lld мс"), duration.count()));
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при балансировке: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnMap(wxCommandEvent& event) {
        try {
            wxTextEntryDialog dialog(this, 
                wxT("Введите операцию для map:\n"
                    "Доступные операции: x+N, x-N, x*N, x/N\n"
                    "где N - любое число (например: x+5, x*2.5, x-3, x/4)\n"
                    "Для комплексных чисел: операции применяются к обеим частям\n"),
                wxT("Map операция"), wxT("x+1"));
            
            if (dialog.ShowModal() != wxID_OK) return;
            
            wxString expr = dialog.GetValue().Trim().Trim(false);
            
            switch (currentType) {
                case TYPE_INT: {
                    char op = 0;
                    long value = 0;
                    if (expr.length() >= 3 && (expr[0] == 'x' || expr[0] == 'X')) {
                        op = expr[1];
                        wxString numStr = expr.Mid(2);
                        if (numStr.ToLong(&value)) {
                            auto func = [op, value](int x) {
                                switch (op) {
                                    case '+': return x + static_cast<int>(value);
                                    case '-': return x - static_cast<int>(value);
                                    case '*': return x * static_cast<int>(value);
                                    case '/': return value != 0 ? x / static_cast<int>(value) : x;
                                    default: return x;
                                }
                            };
                            BinaryTree<int> newTree = intTree.map(func);
                            intTree = newTree;
                            intPanel->SetTree(intTree.getRoot());
                        } else {
                            wxMessageBox(wxT("Неверный числовой формат для int"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    } else {
                        wxMessageBox(wxT("Неверный формат операции. Используйте x+N, x-N, x*N или x/N"), 
                                    wxT("Ошибка"), wxOK | wxICON_ERROR);
                    }
                    break;
                }
                case TYPE_DOUBLE: {
                    char op = 0;
                    double value = 0;
                    if (expr.length() >= 3 && (expr[0] == 'x' || expr[0] == 'X')) {
                        op = expr[1];
                        wxString numStr = expr.Mid(2);
                        if (numStr.ToDouble(&value)) {
                            auto func = [op, value](double x) {
                                switch (op) {
                                    case '+': return x + value;
                                    case '-': return x - value;
                                    case '*': return x * value;
                                    case '/': return value != 0.0 ? x / value : x;
                                    default: return x;
                                }
                            };
                            BinaryTree<double> newTree = doubleTree.map(func);
                            doubleTree = newTree;
                            doublePanel->SetTree(doubleTree.getRoot());
                        } else {
                            wxMessageBox(wxT("Неверный числовой формат для double"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    } else {
                        wxMessageBox(wxT("Неверный формат операции. Используйте x+N, x-N, x*N или x/N"), 
                                    wxT("Ошибка"), wxOK | wxICON_ERROR);
                    }
                    break;
                }
                case TYPE_COMPLEX: {
                    if (expr == "magnitude" || expr == "magnitude()" || expr == "magn") {
                        auto func = [](ComplexNumber x) {
                            return ComplexNumber(x.magnitude(), 0);
                        };
                        BinaryTree<ComplexNumber> newTree = complexTree.map(func);
                        complexTree = newTree;
                        complexPanel->SetTree(complexTree.getRoot());
                    } else {
                        char op = 0;
                        double value = 0;
                        if (expr.length() >= 3 && (expr[0] == 'x' || expr[0] == 'X')) {
                            op = expr[1];
                            wxString numStr = expr.Mid(2);
                            if (numStr.ToDouble(&value)) {
                                auto func = [op, value](ComplexNumber x) {
                                    switch (op) {
                                        case '+': return ComplexNumber(x.getReal() + value, x.getImag() + value);
                                        case '-': return ComplexNumber(x.getReal() - value, x.getImag() - value);
                                        case '*': return ComplexNumber(x.getReal() * value, x.getImag() * value);
                                        case '/': 
                                            return value != 0.0 ? 
                                                ComplexNumber(x.getReal() / value, x.getImag() / value) : 
                                                x;
                                        default: return x;
                                    }
                                };
                                BinaryTree<ComplexNumber> newTree = complexTree.map(func);
                                complexTree = newTree;
                                complexPanel->SetTree(complexTree.getRoot());
                            } else {
                                wxMessageBox(wxT("Неверный числовой формат для комплексного числа"), 
                                            wxT("Ошибка"), wxOK | wxICON_ERROR);
                            }
                        } else {
                            wxMessageBox(wxT("Неверный формат операции. Используйте:\n"
                                            "x+N, x-N, x*N или x/N - для операций с числом\n"), 
                                        wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    }
                    break;
                }
            }
            LogMessage(wxT("Применена операция map: ") + expr);
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при выполнении map: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnReduce(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: {
                    auto sumFunc = [](int acc, int x) { return acc + x; };
                    int result = intTree.reduce<int>(sumFunc, 0);
                    LogMessage(wxString::Format(wxT("Сумма всех элементов: %d"), result));
                    break;
                }
                case TYPE_DOUBLE: {
                    auto sumFunc = [](double acc, double x) { return acc + x; };
                    double result = doubleTree.reduce<double>(sumFunc, 0.0);
                    LogMessage(wxString::Format(wxT("Сумма всех элементов: %.2f"), result));
                    break;
                }
                case TYPE_COMPLEX: {
                    auto sumFunc = [](ComplexNumber acc, ComplexNumber x) { 
                        return ComplexNumber(acc.getReal() + x.getReal(), acc.getImag() + x.getImag()); 
                    };
                    ComplexNumber result = complexTree.reduce<ComplexNumber>(sumFunc, ComplexNumber(0, 0));
                    LogMessage(wxString::Format(wxT("Сумма всех элементов: %.1f+%.1fi"), 
                               result.getReal(), result.getImag()));
                    break;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при выполнении reduce: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnWhere(wxCommandEvent& event) {
        try {
            wxTextEntryDialog dialog(this, 
                wxT("Введите условие для фильтрации where:\n\n"
                    "Доступные форматы условий:\n"
                    "Для int:        x>N  x<N  x==N  x!=N  x>=N  x<=N  x%M==K\n"
                    "Для double:     x>N  x<N  x==N  x!=N  x>=N  x<=N\n"
                    "Для complex:    real>N  imag>N  real==N\n"
                    "Примеры:        'x>5'  'x<=10'  'real==0'\n\n"
                    "Введите условие:"),
                wxT("Операция where"), wxT("x>0"));
            
            if (dialog.ShowModal() != wxID_OK) return;
            
            wxString expr = dialog.GetValue().Trim().Trim(false);
            bool conditionValid = false;
            
            switch (currentType) {
                case TYPE_INT: {
                    if (expr.Contains("%") && expr.Contains("==")) {
                        int pos = expr.Find("%");
                        int posEq = expr.Find("==");
                        if (pos != wxNOT_FOUND && posEq != wxNOT_FOUND && pos < posEq) {
                            long M = 0, K = 0;
                            if (expr.Mid(pos+1, posEq-pos-1).ToLong(&M) && 
                                expr.Mid(posEq+2).ToLong(&K) && M != 0) {
                                auto predicate = [M, K](int x) {
                                    return (x % M) == K;
                                };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                    }
                    
                    if (!conditionValid && expr.length() >= 3 && expr[0] == 'x') {
                        wxString opStr;
                        long value = 0;
                        
                        if (expr[1] == '>' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = ">=";
                            if (expr.Mid(3).ToLong(&value)) {
                                auto predicate = [value](int x) { return x >= value; };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '<' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = "<=";
                            if (expr.Mid(3).ToLong(&value)) {
                                auto predicate = [value](int x) { return x <= value; };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '=' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = "==";
                            if (expr.Mid(3).ToLong(&value)) {
                                auto predicate = [value](int x) { return x == value; };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '!' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = "!=";
                            if (expr.Mid(3).ToLong(&value)) {
                                auto predicate = [value](int x) { return x != value; };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '>' && expr.length() >= 3) {
                            opStr = ">";
                            if (expr.Mid(2).ToLong(&value)) {
                                auto predicate = [value](int x) { return x > value; };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '<' && expr.length() >= 3) {
                            opStr = "<";
                            if (expr.Mid(2).ToLong(&value)) {
                                auto predicate = [value](int x) { return x < value; };
                                BinaryTree<int> newTree = intTree.where(predicate);
                                intTree = newTree;
                                intPanel->SetTree(intTree.getRoot());
                                conditionValid = true;
                            }
                        }
                    }
                    
                    if (!conditionValid) {
                        wxMessageBox(wxT("Неверный формат условия для int. Примеры:\n"
                                        "x>5  x<=10  x==0  x!=1  x%2==0"), 
                                    wxT("Ошибка"), wxOK | wxICON_ERROR);
                    }
                    break;
                }
                case TYPE_DOUBLE: {
                    if (expr.length() >= 3 && expr[0] == 'x') {
                        wxString opStr;
                        double value = 0;
                        
                        if (expr[1] == '>' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = ">=";
                            if (expr.Mid(3).ToDouble(&value)) {
                                auto predicate = [value](double x) { return x >= value; };
                                BinaryTree<double> newTree = doubleTree.where(predicate);
                                doubleTree = newTree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '<' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = "<=";
                            if (expr.Mid(3).ToDouble(&value)) {
                                auto predicate = [value](double x) { return x <= value; };
                                BinaryTree<double> newTree = doubleTree.where(predicate);
                                doubleTree = newTree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '=' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = "==";
                            if (expr.Mid(3).ToDouble(&value)) {
                                auto predicate = [value](double x) { return x == value; };
                                BinaryTree<double> newTree = doubleTree.where(predicate);
                                doubleTree = newTree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '!' && expr[2] == '=' && expr.length() >= 4) {
                            opStr = "!=";
                            if (expr.Mid(3).ToDouble(&value)) {
                                auto predicate = [value](double x) { return x != value; };
                                BinaryTree<double> newTree = doubleTree.where(predicate);
                                doubleTree = newTree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '>' && expr.length() >= 3) {
                            opStr = ">";
                            if (expr.Mid(2).ToDouble(&value)) {
                                auto predicate = [value](double x) { return x > value; };
                                BinaryTree<double> newTree = doubleTree.where(predicate);
                                doubleTree = newTree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                conditionValid = true;
                            }
                        }
                        else if (expr[1] == '<' && expr.length() >= 3) {
                            opStr = "<";
                            if (expr.Mid(2).ToDouble(&value)) {
                                auto predicate = [value](double x) { return x < value; };
                                BinaryTree<double> newTree = doubleTree.where(predicate);
                                doubleTree = newTree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                conditionValid = true;
                            }
                        }
                    }
                    
                    if (!conditionValid) {
                        wxMessageBox(wxT("Неверный формат условия для double. Примеры:\n"
                                        "x>0.5  x<=10.2  x==3.14"), 
                                    wxT("Ошибка"), wxOK | wxICON_ERROR);
                    }
                    break;
                }
                case TYPE_COMPLEX: {
                    if (expr.StartsWith("real")) {
                        double value = 0;
                        bool parsed = false;
                        
                        if (expr.StartsWith("real>=") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getReal() >= value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("real<=") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getReal() <= value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("real==") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getReal() == value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("real!=") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getReal() != value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("real>") && expr.Mid(5).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getReal() > value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("real<") && expr.Mid(5).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getReal() < value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        
                        conditionValid = parsed;
                    } 
                    else if (expr.StartsWith("imag")) {
                        double value = 0;
                        bool parsed = false;
                        
                        if (expr.StartsWith("imag>=") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getImag() >= value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("imag<=") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getImag() <= value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("imag==") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getImag() == value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("imag!=") && expr.Mid(6).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getImag() != value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("imag>") && expr.Mid(5).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getImag() > value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("imag<") && expr.Mid(5).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.getImag() < value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        
                        conditionValid = parsed;
                    }
                    else if (expr.StartsWith("magnitude")) {
                        double value = 0;
                        bool parsed = false;
                        
                        if (expr.StartsWith("magnitude>=") && expr.Mid(11).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.magnitude() >= value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("magnitude<=") && expr.Mid(11).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.magnitude() <= value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("magnitude==") && expr.Mid(11).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.magnitude() == value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("magnitude!=") && expr.Mid(11).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.magnitude() != value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("magnitude>") && expr.Mid(10).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.magnitude() > value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        else if (expr.StartsWith("magnitude<") && expr.Mid(10).ToDouble(&value)) {
                            auto predicate = [value](ComplexNumber x) { return x.magnitude() < value; };
                            BinaryTree<ComplexNumber> newTree = complexTree.where(predicate);
                            complexTree = newTree;
                            complexPanel->SetTree(complexTree.getRoot());
                            parsed = true;
                        }
                        
                        conditionValid = parsed;
                    }
                    
                    if (!conditionValid) {
                        wxMessageBox(wxT("Неверный формат условия для complex. Примеры:\n"
                                        "real>0  imag==0  real!=1"), 
                                    wxT("Ошибка"), wxOK | wxICON_ERROR);
                    }
                    break;
                }
            }
            
            if (conditionValid) {
                LogMessage(wxT("Применена операция where: ") + expr);
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при выполнении where: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnExtractSubtree(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: {
                    long value = wxGetNumberFromUser(wxT("Введите значение корня поддерева:"), wxT("Значение:"), 
                                                   wxT("Извлечение поддерева"), 0, INT_MIN, INT_MAX, this);
                    if (value != -1) {
                        BinaryTree<int> subtree = intTree.extractSubtree(static_cast<int>(value));
                        if (!subtree.isEmpty()) {
                            intTree = subtree;
                            intPanel->SetTree(intTree.getRoot());
                            LogMessage(wxString::Format(wxT("Извлечено поддерево с корнем %ld"), value));
                        } else {
                            wxMessageBox(wxT("Элемент не найден"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    }
                    break;
                }
                case TYPE_DOUBLE: {
                    wxTextEntryDialog dialog(this, wxT("Введите значение корня поддерева:"), wxT("Извлечение поддерева"));
                    if (dialog.ShowModal() == wxID_OK) {
                        double value;
                        if (dialog.GetValue().ToDouble(&value)) {
                            BinaryTree<double> subtree = doubleTree.extractSubtree(value);
                            if (!subtree.isEmpty()) {
                                doubleTree = subtree;
                                doublePanel->SetTree(doubleTree.getRoot());
                                LogMessage(wxString::Format(wxT("Извлечено поддерево с корнем %.2f"), value));
                            } else {
                                wxMessageBox(wxT("Элемент не найден"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                            }
                        }
                    }
                    break;
                }
                case TYPE_COMPLEX: {
                    ComplexNumberInputDialog dialog(this);
                    if (dialog.ShowModal() == wxID_OK) {
                        ComplexNumber value = dialog.GetValue();
                        BinaryTree<ComplexNumber> subtree = complexTree.extractSubtree(value);
                        if (!subtree.isEmpty()) {
                            complexTree = subtree;
                            complexPanel->SetTree(complexTree.getRoot());
                            LogMessage(wxString::Format(wxT("Извлечено поддерево с корнем %.1f+%.1fi"), 
                                       value.getReal(), value.getImag()));
                        } else {
                            wxMessageBox(wxT("Элемент не найден"), wxT("Ошибка"), wxOK | wxICON_ERROR);
                        }
                    }
                    break;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при извлечении поддерева: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
    
    void OnTest(wxCommandEvent& event) {
        PerformanceTestFrame* testFrame = new PerformanceTestFrame(this);
        testFrame->Show();
    }
    
    void OnTraversal(wxCommandEvent& event) {
        const wxString choices[] = {
            wxT("КЛП (Корень Лево Право)"),
            wxT("КПЛ (Корень Право Лево)"),
            wxT("ЛПК (Лево Право Корень)"),
            wxT("ЛКП (Лево Корень Право)"),
            wxT("ПЛК (Право Лево Корень)"),
            wxT("ПКЛ (Право Корень Лево)")
        };
        
        wxSingleChoiceDialog dialog(this, 
            wxT("Выберите тип обхода дерева:"), 
            wxT("Выбор обхода"),
            WXSIZEOF(choices), choices);
        
        if (dialog.ShowModal() == wxID_OK) {
            int selection = dialog.GetSelection();
            std::string format;
            
            switch (selection) {
                case 0: format = "KLP"; break;
                case 1: format = "KPL"; break;
                case 2: format = "LPK"; break;
                case 3: format = "LKP"; break;
                case 4: format = "PLK"; break;
                case 5: format = "PKL"; break;
            }
            
            try {
                wxString result;
                switch (currentType) {
                    case TYPE_INT: 
                        result = wxString(intTree.serialize(format));
                        break;
                    case TYPE_DOUBLE:
                        result = wxString(doubleTree.serialize(format));
                        break;
                    case TYPE_COMPLEX:
                        result = wxString(complexTree.serialize(format));
                        break;
                }
                
                LogMessage(wxString::Format(wxT("Результат обхода %s: %s"), 
                           choices[selection], result));
            } catch (const std::exception& e) {
                wxMessageBox(wxString::Format(wxT("Ошибка при обходе: %s"), e.what()), 
                            wxT("Ошибка"), wxOK | wxICON_ERROR);
            }
        }
    }
    
    void OnMerge(wxCommandEvent& event) {
        try {
            switch (currentType) {
                case TYPE_INT: {
                    BinaryTree<int> tempTree;
                    long count = wxGetNumberFromUser(wxT("Введите количество элементов для слияния:"), 
                        wxT("Количество:"), wxT("Слияние деревьев"), 5, 1, 100, this);
                    
                    if (count == -1) return;
                    
                    std::random_device rd;
                    std::mt19937 gen(rd());
                    std::uniform_int_distribution<> dis(1, 1000);
                    
                    for (long i = 0; i < count; i++) {
                        tempTree.insert(dis(gen));
                    }
                    
                    intTree.merge(tempTree);
                    intPanel->SetTree(intTree.getRoot());
                    LogMessage(wxString::Format(wxT("Дерево слито с %ld случайными элементами"), count));
                    break;
                }
                case TYPE_DOUBLE: {
                    BinaryTree<double> tempTree;
                    long count = wxGetNumberFromUser(wxT("Введите количество элементов для слияния:"), 
                        wxT("Количество:"), wxT("Слияние деревьев"), 5, 1, 100, this);
                    
                    if (count == -1) return;
                    
                    std::random_device rd;
                    std::mt19937 gen(rd());
                    std::uniform_real_distribution<> dis(1.0, 1000.0);
                    
                    for (long i = 0; i < count; i++) {
                        tempTree.insert(dis(gen));
                    }
                    
                    doubleTree.merge(tempTree);
                    doublePanel->SetTree(doubleTree.getRoot());
                    LogMessage(wxString::Format(wxT("Дерево слито с %ld случайными элементами"), count));
                    break;
                }
                case TYPE_COMPLEX: {
                    BinaryTree<ComplexNumber> tempTree;
                    long count = wxGetNumberFromUser(wxT("Введите количество элементов для слияния:"), 
                        wxT("Количество:"), wxT("Слияние деревьев"), 5, 1, 100, this);
                    
                    if (count == -1) return;
                    
                    std::random_device rd;
                    std::mt19937 gen(rd());
                    std::uniform_real_distribution<> dis(1.0, 1000.0);
                    
                    for (long i = 0; i < count; i++) {
                        tempTree.insert(ComplexNumber(dis(gen), dis(gen)));
                    }
                    
                    complexTree.merge(tempTree);
                    complexPanel->SetTree(complexTree.getRoot());
                    LogMessage(wxString::Format(wxT("Дерево слито с %ld случайными элементами"), count));
                    break;
                }
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::Format(wxT("Ошибка при слиянии: %s"), e.what()), 
                        wxT("Ошибка"), wxOK | wxICON_ERROR);
        }
    }
};

class TreeApp : public wxApp {
public:
    virtual bool OnInit() {
        MainFrame* frame = new MainFrame();
        frame->Show();
        return true;
    }
};
wxIMPLEMENT_APP(TreeApp);