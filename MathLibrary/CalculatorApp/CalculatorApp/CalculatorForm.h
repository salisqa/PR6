#pragma once

#include <Windows.h>
#include <cmath>
#include <string>
#include <stdexcept>

namespace CalculatorApp {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    // Тип указателя на функцию для динамического импорта
    typedef double (*MathFunc)(double, double);

    public ref class CalculatorForm : public System::Windows::Forms::Form {
    private:
        // ПРАВИЛЬНО: используем array<T>^ вместо T[]
        System::Windows::Forms::TextBox^ textBoxDisplay;
        array<System::Windows::Forms::Button^>^ buttons;  // ← ИСПРАВЛЕНО: управляемый массив
        System::Windows::Forms::Label^ labelDeveloper;

        // Переменные состояния калькулятора
        double currentValue;
        double storedValue;
        String^ currentOperation;
        bool isNewInput;
        bool hasError;

        // DLL handles для динамического импорта
        HMODULE hMathLibrary;
        MathFunc pSubtract;
        MathFunc pDivide;

    public:
        CalculatorForm(void) {
            // Инициализация массива
            buttons = gcnew array<System::Windows::Forms::Button^>(20);  // ← ИСПРАВЛЕНО
            InitializeComponent();
            currentValue = 0;
            storedValue = 0;
            currentOperation = "";
            isNewInput = true;
            hasError = false;

            // Загрузка функций для динамического импорта
            LoadDynamicFunctions();
        }

    protected:
        ~CalculatorForm() {
            if (hMathLibrary) {
                FreeLibrary(hMathLibrary);
            }
        }

    private:
        void LoadDynamicFunctions() {
            // Динамическая загрузка DLL
            hMathLibrary = LoadLibrary(L"MathLibrary.dll");
            if (hMathLibrary) {
                // Получение адресов функций
                pSubtract = (MathFunc)GetProcAddress(hMathLibrary, "Subtract");
                pDivide = (MathFunc)GetProcAddress(hMathLibrary, "Divide");

                if (!pSubtract || !pDivide) {
                    MessageBox::Show(this, "Не удалось загрузить функции из DLL",
                        "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
            else {
                MessageBox::Show(this, "Не удалось загрузить MathLibrary.dll",
                    "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void InitializeComponent(void) {
            this->textBoxDisplay = (gcnew System::Windows::Forms::TextBox());
            this->labelDeveloper = (gcnew System::Windows::Forms::Label());
            this->SuspendLayout();

            // Настройка поля ввода/отображения
            this->textBoxDisplay->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 24,
                System::Drawing::FontStyle::Bold));
            this->textBoxDisplay->Location = System::Drawing::Point(12, 12);
            this->textBoxDisplay->Name = L"textBoxDisplay";
            this->textBoxDisplay->ReadOnly = true;
            this->textBoxDisplay->Size = System::Drawing::Size(260, 44);
            this->textBoxDisplay->TabIndex = 0;
            this->textBoxDisplay->TextAlign = System::Windows::Forms::HorizontalAlignment::Right;
            this->textBoxDisplay->Text = L"0";

            // Надписи на кнопках
            array<String^>^ buttonLabels = {
                L"1", L"2", L"3", L"*", L"%",
                L"4", L"5", L"6", L"/", L"√",
                L"7", L"8", L"9", L"-", L"=",
                L"0", L",", L"+", L"C"
            };

            // Расположение кнопок на форме (координаты X, Y)
            int layout[19][2] = {
                {0,0}, {1,0}, {2,0}, {3,0}, {4,0},
                {0,1}, {1,1}, {2,1}, {3,1}, {4,1},
                {0,2}, {1,2}, {2,2}, {3,2}, {4,2},
                {0,3}, {1,3}, {2,3}, {3,3}
            };

            // Создание кнопок - ИСПРАВЛЕННЫЙ СИНТАКСИС
            for (int i = 0; i < 19; i++) {
                buttons[i] = gcnew System::Windows::Forms::Button();  // ← ИСПРАВЛЕНО
                buttons[i]->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14,
                    System::Drawing::FontStyle::Bold));
                buttons[i]->Size = System::Drawing::Size(50, 40);
                buttons[i]->Location = System::Drawing::Point(12 + layout[i][0] * 52,
                    65 + layout[i][1] * 45);
                buttons[i]->Text = buttonLabels[i];
                buttons[i]->UseVisualStyleBackColor = true;
                buttons[i]->Click += gcnew System::EventHandler(this, &CalculatorForm::Button_Click);

                // Стилизация кнопок
                if (buttonLabels[i] == L"*" || buttonLabels[i] == L"/" ||
                    buttonLabels[i] == L"-" || buttonLabels[i] == L"+" ||
                    buttonLabels[i] == L"=" || buttonLabels[i] == L"C") {
                    buttons[i]->BackColor = System::Drawing::Color::FromArgb(255, 224, 224);
                    buttons[i]->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
                }
                if (buttonLabels[i] == L"%") {
                    buttons[i]->BackColor = System::Drawing::Color::FromArgb(224, 224, 255);
                }
                if (buttonLabels[i] == L"√") {
                    buttons[i]->BackColor = System::Drawing::Color::FromArgb(224, 255, 224);
                }

                this->Controls->Add(buttons[i]);
            }

            // Кнопка C (очистка) - красноватого цвета
            buttons[18]->BackColor = System::Drawing::Color::FromArgb(255, 192, 192);

            // Информация о разработчике
            this->labelDeveloper->AutoSize = true;
            this->labelDeveloper->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8));
            this->labelDeveloper->Location = System::Drawing::Point(12, 260);
            this->labelDeveloper->Size = System::Drawing::Size(260, 20);
            this->labelDeveloper->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->labelDeveloper->Text = L"Калькулятор v1.0 | Разработчик: ИСР Microsoft Visual Studio";
            this->Controls->Add(this->labelDeveloper);

            // Настройка главного окна
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(284, 291);
            this->Controls->Add(this->textBoxDisplay);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"CalculatorForm";
            this->Text = L"Калькулятор";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        // Обработчик нажатия кнопок
        void Button_Click(System::Object^ sender, System::EventArgs^ e) {
            if (hasError) {
                ResetCalculator();
            }

            System::Windows::Forms::Button^ btn = safe_cast<System::Windows::Forms::Button^>(sender);
            String^ buttonText = btn->Text;

            // Обработка цифр
            if (buttonText == L"0" || buttonText == L"1" || buttonText == L"2" ||
                buttonText == L"3" || buttonText == L"4" || buttonText == L"5" ||
                buttonText == L"6" || buttonText == L"7" || buttonText == L"8" ||
                buttonText == L"9") {
                AppendDigit(buttonText);
            }
            // Десятичная запятая
            else if (buttonText == L",") {
                AppendDecimalPoint();
            }
            // Математические операции
            else if (buttonText == L"+" || buttonText == L"-" || buttonText == L"*" ||
                buttonText == L"/" || buttonText == L"%" || buttonText == L"√") {
                PerformOperation(buttonText);
            }
            // Вычисление результата
            else if (buttonText == L"=") {
                CalculateResult();
            }
            // Очистка
            else if (buttonText == L"C") {
                ClearAll();
            }
        }

        void AppendDigit(String^ digit) {
            if (isNewInput) {
                textBoxDisplay->Text = digit;
                isNewInput = false;
            }
            else {
                if (textBoxDisplay->Text == L"0") {
                    textBoxDisplay->Text = digit;
                }
                else {
                    textBoxDisplay->Text += digit;
                }
            }
            currentValue = Double::Parse(textBoxDisplay->Text);
        }

        void AppendDecimalPoint() {
            if (isNewInput) {
                textBoxDisplay->Text = L"0,";
                isNewInput = false;
            }
            else if (!textBoxDisplay->Text->Contains(L",")) {
                textBoxDisplay->Text += L",";
            }
            currentValue = Double::Parse(textBoxDisplay->Text);
        }

        void PerformOperation(String^ operation) {
            if (!isNewInput) {
                storedValue = currentValue;
                currentOperation = operation;
                isNewInput = true;
            }
            else {
                currentOperation = operation;
            }
        }

        void CalculateResult() {
            if (currentOperation == L"") return;

            double result = 0;
            bool error = false;

            try {
                if (currentOperation == L"+") {
                    // ВРЕМЕННО: используем прямое сложение, пока нет DLL
                    result = storedValue + currentValue;
                    // result = Add(storedValue, currentValue);  // когда будет DLL
                }
                else if (currentOperation == L"-") {
                    // ВРЕМЕННО: используем прямое вычитание, пока нет DLL
                    result = storedValue - currentValue;
                    // if (pSubtract) {
                    //     result = pSubtract(storedValue, currentValue);
                    // } else {
                    //     throw gcnew Exception(L"Функция вычитания не загружена");
                    // }
                }
                else if (currentOperation == L"*") {
                    // ВРЕМЕННО: используем прямое умножение, пока нет DLL
                    result = storedValue * currentValue;
                    // result = Multiply(storedValue, currentValue);  // когда будет DLL
                }
                else if (currentOperation == L"/") {
                    // ВРЕМЕННО: используем прямое деление, пока нет DLL
                    if (currentValue == 0) {
                        throw gcnew Exception(L"Деление на ноль!");
                    }
                    result = storedValue / currentValue;
                    // if (pDivide) {
                    //     result = pDivide(storedValue, currentValue);
                    // } else {
                    //     throw gcnew Exception(L"Функция деления не загружена");
                    // }
                }
                else if (currentOperation == L"%") {
                    // ПРОЦЕНТЫ (реализовано в host-приложении)
                    result = storedValue * (currentValue / 100.0);
                }
                else if (currentOperation == L"√") {
                    // КВАДРАТНЫЙ КОРЕНЬ (реализовано в host-приложении)
                    if (currentValue < 0) {
                        MessageBox::Show(this, L"Невозможно извлечь корень из отрицательного числа!",
                            L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                        error = true;
                    }
                    else {
                        result = sqrt(currentValue);
                    }
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show(this, ex->Message,
                    L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                error = true;
            }

            if (!error) {
                currentValue = result;
                textBoxDisplay->Text = result.ToString();
                isNewInput = true;
                currentOperation = "";
            }
            else {
                hasError = true;
            }
        }

        void ClearAll() {
            currentValue = 0;
            storedValue = 0;
            currentOperation = "";
            isNewInput = true;
            hasError = false;
            textBoxDisplay->Text = L"0";
        }

        void ResetCalculator() {
            ClearAll();
        }
    };
}