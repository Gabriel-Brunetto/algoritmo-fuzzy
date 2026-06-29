# Trabalho Final de Inteligência Artificial: Lógica Fuzzy — Grupo 11

**Integrantes:**
- Eduardo Ongaratto
- Gabriel Brunetto de Quadros
- João Guilherme Stefani Piccolo
- Vinícius Alexandre Lucas

---

## O programa escrito

Este programa implementa um **controlador de temperatura baseado em lógica Fuzzy** para estufas, utilizando como referência a faixa de temperatura ideal para o cultivo de orquídeas (**15,5°C a 26,6°C**).

O sistema recebe uma temperatura de entrada (em graus Celsius), avalia o grau de pertinência dessa temperatura em relação a três conjuntos fuzzy (*fria*, *ideal* e *quente*), e calcula a potência de ajuste recomendada para um aquecedor, indicando se ele deve ser reduzido, mantido ou aumentado.

### Como compilar e executar

**Pré-requisitos:** compilador C++ (g++ recomendado)

```bash
g++ -o controlador_fuzzy controlador_fuzzy.cpp
./controlador_fuzzy
```

O programa entra em loop, aguardando entradas de temperatura pelo terminal. Para encerrá-lo, use `Ctrl+C` (ou o equivalente no seu sistema operacional).

### Exemplo de saída

```
Insira a temperatura: 10

─────────────────────────────────────────────────
Entrada: 10.0°C [FRIA]

> mu(quente) = 0.000  [                         ]
> mu(ideal)  = 0.000  [                         ]
> mu(fria)   = 1.000  [=========================]

> Potencia do aquecedor: 89.3  [================]
─────────────────────────────────────────────────
```

### Estrutura do código

| Componente | Descrição |
|---|---|
| `triangular()` | Função de pertinência triangular genérica |
| `ombro_esquerdo()` / `ombro_direito()` | Funções de pertinência para extremos do universo |
| `pertinencia_fria/ideal/quente()` | Fuzzificação da temperatura de entrada |
| `pertinencia_reduzir/manter/aumentar()` | Funções de pertinência da variável de saída |
| `desfuzzificacao()` | Método do centroide (integração numérica com 2000 passos) |
| `controlador_fuzzy()` | Núcleo do sistema: aplica as regras e retorna o resultado |
| `exibir_resultado()` | Exibição formatada com gráficos de barra coloridos no terminal |

### Parâmetros do universo de discurso

| Variável | Mínimo | Máximo |
|---|---|---|
| Temperatura de entrada | 0,0°C | 35,0°C (extremos) |
| Potência do aquecedor | 0% | 100% |
| Faixa de referência ideal | 15,5°C | 26,6°C |

> Entradas acima de 45°C são aceitas, mas extrapolam o universo de discurso e produzem resultados fora do comportamento esperado — o programa avisa o usuário nesses casos.

---

## Sobre a lógica Fuzzy

A lógica Fuzzy (ou lógica difusa) é um paradigma de raciocínio que estende a lógica clássica binária (verdadeiro/falso) para lidar com **graus de verdade**. Em vez de uma variável pertencer ou não a um conjunto, ela pode pertencer *parcialmente*, com um grau entre 0 e 1.

Isso torna a lógica Fuzzy especialmente adequada para modelar fenômenos contínuos e incertos — como temperatura, pressão ou velocidade — de forma próxima ao raciocínio humano ("está *um pouco* frio", "está *muito* quente").

### Estrutura de um sistema Fuzzy

Um sistema de controle Fuzzy típico opera em três etapas:

```
Entrada numérica
      │
      ▼
┌─────────────────┐
│  Fuzzificação   │  ← Converte o valor numérico em graus de pertinência
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│    Inferência   │  ← Aplica as regras SE...ENTÃO
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Defuzzificação  │  ← Converte o resultado fuzzy de volta em um número
└────────┬────────┘
         │
         ▼
    Saída numérica
```

### Como este projeto aplica cada etapa

**1. Fuzzificação**

A temperatura de entrada é avaliada em três conjuntos fuzzy usando funções de pertinência:

- **Fria:** ombro esquerdo — grau máximo para temperaturas muito baixas, decrescendo até o pico ideal.
- **Ideal:** triângulo centrado em 21,05°C (média entre 15,5 e 26,6), com suporte entre ~9,95°C e ~32,15°C.
- **Quente:** ombro direito — crescente a partir do pico ideal, máximo para temperaturas muito altas.

**2. Inferência (regras)**

As regras aplicadas são diretas e intuitivas:

| Se a temperatura é... | Então o aquecedor deve... |
|---|---|
| Fria | Aumentar |
| Ideal | Manter |
| Quente | Reduzir |

O peso de cada consequente é igual ao grau de pertinência do antecedente correspondente.

**3. Defuzzificação**

O método utilizado é o **centroide** (Center of Gravity), que integra numericamente a área resultante da agregação das funções de saída ponderadas e retorna o ponto de equilíbrio. A integração usa 2000 passos uniformes no intervalo [0%, 100%].

### Por que Fuzzy para controle de temperatura?

Sistemas de controle clássicos (como on/off ou PID) requerem modelagem precisa da planta. A lógica Fuzzy permite construir controladores robustos a partir de **regras linguísticas**, sem necessidade de um modelo matemático explícito do ambiente — o que é vantajoso em cenários como estufas, onde fatores externos (umidade, ventilação, insolação) tornam a dinâmica difícil de modelar com precisão.
