#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

const double TEMP_REF_MIN = 15.5;
const double TEMP_REF_MAX = 26.6;
const double TEMP_EXTREMO_FRIO = 0.0;
const double TEMP_EXTREMO_QUENTE = 35.0;
const double TEMP_PICO_IDEAL = (TEMP_REF_MIN+TEMP_REF_MAX)/2.0;

//"cog" sendo uma abreviacoa pra centro de gravidade
const double COG_POTENCIA_MIN = 5.0;
const double COG_POTENCIA_MAX = 95.0;
const double SAIDA_LIMITE_REDUZIR  = COG_POTENCIA_MIN*3.0;
const double SAIDA_LIMITE_AUMENTAR = COG_POTENCIA_MAX*3.0-200.0;

const string cor_default = "\033[0m";
const string verde = "\033[92m";
const string azul = "\033[94m";
const string vermelho = "\033[91m";
const string amarelo = "\033[93m";



double triangular(double x, double a, double b, double c) {
    if (x<=a || x>=c) return 0.0;
    return max(0.0, min((x-a)/(b-a), (c-x)/(c-b)));
}

double ombro_esquerdo(double x, double pico, double direita) {
    if (x <= pico) return 1.0;
    if (x >= direita) return 0.0;
    return (direita-x)/(direita-pico);
}

double ombro_direito(double x, double esquerda, double pico) {
    if (x <= esquerda) return 0.0;
    if (x >= pico) return 1.0;
    return (x-esquerda)/(pico-esquerda);
}




double pertinencia_fria(double t) {
    return ombro_esquerdo(t, TEMP_EXTREMO_FRIO, TEMP_PICO_IDEAL);
}

double pertinencia_ideal(double t) {
    return triangular(t, 2.0*TEMP_REF_MIN - TEMP_PICO_IDEAL, TEMP_PICO_IDEAL, 2.0*TEMP_REF_MAX-TEMP_PICO_IDEAL);
}

double pertinencia_quente(double t) {
    return ombro_direito(t, TEMP_PICO_IDEAL, TEMP_EXTREMO_QUENTE);
}



double pertinencia_reduzir(double p) {
    return ombro_esquerdo(p, 0.0, SAIDA_LIMITE_REDUZIR);
}

double pertinencia_manter(double p) {
    return triangular(p, SAIDA_LIMITE_REDUZIR/3.0, 50.0, 100.0-SAIDA_LIMITE_REDUZIR/3.0);
}

double pertinencia_aumentar(double p) {
    return ombro_direito(p, SAIDA_LIMITE_AUMENTAR, 100.0);
}



double desfuzzificacao(double peso_reduzir, double peso_manter, double peso_aumentar, int passos = 2000) {
    double numerador = 0.0, denominador = 0.0;
    for (int i=0; i<=passos; i++) {
        double p_saida = 100.0*i/passos;

        double pertinencia_agregada = max({
            min(peso_reduzir, pertinencia_reduzir(p_saida)),
            min(peso_manter, pertinencia_manter(p_saida)),
            min(peso_aumentar, pertinencia_aumentar(p_saida))
        });

        numerador += p_saida * pertinencia_agregada;
        denominador += pertinencia_agregada;
    }
    return (denominador > 1e-9) ? numerador/denominador : 0.0;
}

struct resultado_fuzzy {
    double grau_fria;
    double grau_ideal;
    double grau_quente;
    double potencia;
};



resultado_fuzzy controlador_fuzzy(double temperatura) {
    double fria   = pertinencia_fria(temperatura);
    double ideal  = pertinencia_ideal(temperatura);
    double quente = pertinencia_quente(temperatura);

    double peso_aumentar = fria;
    double peso_manter = ideal;
    double peso_reduzir  = quente;

    double potencia = desfuzzificacao(peso_reduzir, peso_manter, peso_aumentar);

    return { fria, ideal, quente, potencia };
}

//essa funcao aqui nao possui influencia no funcionamento do fuzzy, ela so gera os graficos de barra da saida
string barra_graf(double v, int largura = 25, const string& cor = "") {
    int qtd_barras = static_cast<int>(v*largura+0.5);
    qtd_barras = max(0, min(qtd_barras, largura));
    string barras = cor.empty() ? string(qtd_barras, '=') : cor + string(qtd_barras, '=') + cor_default;
    return "[" + barras + string(largura-qtd_barras, ' ') + "]";
}

void exibir_resultado(double temp) {
    resultado_fuzzy resultado = controlador_fuzzy(temp);

    string status;
    string cor_status;
    if (resultado.grau_fria >= resultado.grau_ideal && resultado.grau_fria >= resultado.grau_quente){
        status = "FRIA";
        cor_status = azul;
    } else if (resultado.grau_quente >= resultado.grau_ideal && resultado.grau_quente >= resultado.grau_fria) {
        status = "QUENTE";
        cor_status = vermelho;
    } else {
        status = "IDEAL";
        cor_status = verde;
    }

    cout << endl;
    cout << "─────────────────────────────────────────────────" << endl;
    cout << fixed << setprecision(3);
    cout << "Entrada: " << setprecision(1) << temp << "°C [" << cor_status << status << cor_default << "]" << endl << endl;
    
    cout << setprecision(3);
    cout << "> mu(quente) = " << setw(5) << resultado.grau_quente << "  " << barra_graf(resultado.grau_quente, 25, vermelho) << endl;
    cout << "> mu(ideal) = " << setw(5) << resultado.grau_ideal  << "   " << barra_graf(resultado.grau_ideal,  25, verde) << endl;
    cout << "> mu(fria) = " << setw(5) << resultado.grau_fria   << "    " << barra_graf(resultado.grau_fria,   25, azul) << endl;
    cout << endl;
    
    cout << "> Potencia do aquecedor: " << setprecision(1) << resultado.potencia << "  " << barra_graf(resultado.potencia/100.0, 16, amarelo) << endl;
    cout << "─────────────────────────────────────────────────" << endl;
}

int main() {
    cout << "Controlador de temperatura para estufas com lógica Fuzzy" << endl;
    cout << "- O sistema usa como referência a temperatura ideal para o cultivo de orquídeas, de 15.5 a 26.6 graus Celsius;" << endl;
    cout << "- Os valores de mu() indicam o grau de pertinência da temperatura em relação às regras da análise fuzzy;" << endl;
    cout << "- O nível do aquecedor indica o quanto este componente deveria ser ajustado para atingir ou manter a temperatura ideal;" << endl;
    cout << "- O universo de discurso opera na range de 0 a 45 graus Celsius;" << endl;
    cout << "- Use o comando de cancelar um programa do seu sistema para fechar o controlador." << endl;

    double temperatura;
    while (true) {
        cout << endl;
        cout << "Insira a temperatura: ";
        if (!(cin >> temperatura)) break;
        if (temperatura > 45) {
            cout << "A temperatura inserida ultrapassa o universo de discurso de 0 a 45 graus Celsius, e irá extrapolar o resultado!" << endl;
        }
        exibir_resultado(temperatura);
    }
    
    return 0;
}
