<div align="center">

# 📡 portal-evil-esp32-wroom

### Laboratório educacional de segurança Wi-Fi para ESP32-WROOM

*Entenda, com autorização, como ataques a redes sem fio funcionam — para saber defender.*

<br>

[![Platform](https://img.shields.io/badge/platform-ESP32--WROOM-000000?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Language](https://img.shields.io/badge/C%2B%2B-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/license-MIT-green?style=for-the-badge)](LICENSE)
[![Purpose](https://img.shields.io/badge/uso-educacional-blue?style=for-the-badge)](#-aviso-legal-e-ético)

<br>

> [!WARNING]
> **Projeto estritamente educacional.** Existe para **estudo, pesquisa e conscientização**
> sobre segurança de redes Wi-Fi. **Não** é um tutorial de ataque e **não** deve ser usado
> contra pessoas, dispositivos ou redes sem **autorização formal por escrito**.
> Leia o [Aviso legal e ético](#-aviso-legal-e-ético) antes de tudo.

</div>

<br>

## 📑 Sumário

<table>
<tr>
<td>

- [🎯 O que este projeto demonstra](#-o-que-este-projeto-demonstra)
- [🗂️ Estrutura do repositório](#️-estrutura-do-repositório)
- [🧰 Pré-requisitos](#-pré-requisitos)

</td>
<td>

- [⚖️ Aviso legal e ético](#-aviso-legal-e-ético)
- [🛡️ Como se defender](#️-como-se-defender-dessas-técnicas)
- [🧪 Uso responsável em laboratório](#-uso-responsável-em-laboratório)

</td>
<td>

- [📄 Licença](#-licença)
- [👤 Autor](#-autor)

</td>
</tr>
</table>

<br>

## 🎯 O que este projeto demonstra

O repositório contém **dois sketches independentes**, cada um ilustrando um conceito clássico
de testes de segurança wireless. O foco é **entender o mecanismo** para reconhecê-lo, testá-lo
com autorização e — principalmente — **defender** redes contra ele.

<table>
  <thead>
    <tr>
      <th width="180">Sketch</th>
      <th>Conceito demonstrado</th>
      <th>Por que estudar</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><a href="captive-portal/">📶 <code>captive-portal/</code></a></td>
      <td><b>Captive portal</b> — AP aberto que redireciona qualquer requisição para uma página local (DNS <i>spoofing</i> + servidor HTTP embarcado).</td>
      <td>Entender como portais cativos funcionam e por que inserir credenciais em redes abertas é perigoso.</td>
    </tr>
    <tr>
      <td><a href="NetworkDeAuth/">⚡ <code>NetworkDeAuth/</code></a></td>
      <td><b>Deauthentication</b> — envio de quadros de gerência 802.11 que derrubam clientes de um AP; na prática, uma <b>negação de serviço (DoS)</b> sobre Wi-Fi.</td>
      <td>Entender por que o Wi-Fi tradicional é vulnerável a esse DoS e qual a mitigação (802.11w).</td>
    </tr>
  </tbody>
</table>

> [!NOTE]
> Os dois sketches são mantidos **separados de propósito**. Combiná-los para derrubar vítimas
> de uma rede legítima e forçá-las a um portal falso é a cadeia de ataque *evil twin* —
> **fora do escopo** deste repositório.

> [!TIP]
> As páginas de exemplo imitam telas de login. Para estudo e *awareness training*,
> **substitua-as por uma página neutra** (ex.: *"Termos de uso da rede Wi-Fi"*), sem imitar
> nenhuma marca real. Imitar o login de uma empresa real para capturar senhas é crime, mesmo
> em testes.

<br>

## 🗂️ Estrutura do repositório

```
portal-evil-esp32-wroom/
├── 📶 captive-portal/
│   └── captive-portal.ino      # Demonstração de portal cativo
├── ⚡ NetworkDeAuth/
│   └── NetworkDeAuth.ino       # Demonstração de deauthentication (DoS 802.11)
├── 📄 .gitignore
├── 📄 LICENSE                  # MIT
└── 📄 README.md
```

Cada `.ino` fica numa pasta de mesmo nome, como o Arduino IDE exige para abrir o sketch.

<br>

## 🧰 Pré-requisitos

<table>
<tr><td>🔌 <b>Hardware</b></td><td>Placa <b>ESP32-WROOM</b> — sua, usada exclusivamente em laboratório fechado.</td></tr>
<tr><td>💻 <b>Software</b></td><td><b>Arduino IDE</b> com o <i>core</i> ESP32, ou PlatformIO.</td></tr>
<tr><td>📚 <b>Conhecimento</b></td><td>Noções básicas de redes 802.11.</td></tr>
</table>

> [!IMPORTANT]
> Este README **não** inclui passo a passo de implantação ou de "ataque". A compilação de um
> sketch Arduino é um procedimento padrão e documentado oficialmente; o foco aqui é o
> **conceito e a defesa**, não a operação contra terceiros.

<br>

## ⚖️ Aviso legal e ético

> [!CAUTION]
> **Operar estas técnicas contra redes, dispositivos ou pessoas sem autorização é crime.**

No Brasil, dependendo da conduta, pode haver enquadramento em:

| Norma | Alcance |
|---|---|
| **Lei nº 12.737/2012** (*"Carolina Dieckmann"*) | Invasão de dispositivo informático e interceptação de dados (arts. 154-A e seg. do CP). |
| **Lei nº 12.965/2014** (Marco Civil) | Proteção de dados e comunicações. |
| **Lei nº 13.709/2018** (LGPD) | Tratamento indevido de dados pessoais, como senhas. |
| Código Penal | Estelionato e interrupção de serviço, entre outros. |

Capturar credenciais de terceiros, imitar marcas para enganar usuários ou derrubar a conexão
de outras pessoas são atos ilícitos — independentemente de intenção "educacional".

O autor e os contribuidores **não se responsabilizam** por qualquer uso indevido. Ao usar este
material, você assume integralmente a responsabilidade legal por seus atos.

✅ **Use somente em equipamentos e redes que você possui, ou sob contrato/escopo de pentest
autorizado por escrito.**

<br>

## 🛡️ Como se defender dessas técnicas

A parte mais valiosa do estudo.

<details open>
<summary><b>Contra captive portals / evil twins</b></summary>

<br>

- Desconfie de redes Wi-Fi abertas que pedem login; **nunca** informe senhas reais nelas.
- Prefira redes com **WPA2/WPA3** e verifique o certificado em portais corporativos.
- Use **VPN** em redes não confiáveis.
- Em ambientes corporativos, faça *wireless monitoring* para detectar **rogue APs**
  (SSIDs duplicados, BSSIDs inesperados).

</details>

<details open>
<summary><b>Contra deauthentication (DoS)</b></summary>

<br>

- Habilite **802.11w (Management Frame Protection / PMF)** no AP e nos clientes — mitigação
  direta contra quadros de deauth forjados. O **WPA3 já exige PMF**.
- Monitore picos anormais de quadros de *deauth*/*disassoc* com um IDS wireless
  (ex.: **Kismet**, **nzyme**).
- Prefira redes cabeadas para serviços críticos.

</details>

<br>

## 🧪 Uso responsável em laboratório

```mermaid
flowchart LR
    A[🔒 Lab isolado<br/>só equipamentos seus] --> B[📄 Página genérica<br/>sem marcas]
    B --> C[🧾 Documentar<br/>como relatório de pentest]
    C --> D[🗑️ Apagar dados<br/>coletados após análise]
```

1. Monte um **laboratório isolado** — AP e clientes **seus**, sem outras redes ou pessoas no alcance do rádio.
2. Use **páginas genéricas**, sem imitar marcas.
3. Documente como um relatório de pentest: objetivo, escopo, evidências, mitigação. Isso vale muito mais em um portfólio de segurança do que a ferramenta em si.
4. **Apague** quaisquer dados coletados em teste após a análise.

<br>

## 📄 Licença

Distribuído sob a **Licença MIT** — veja [`LICENSE`](LICENSE).

A licença cobre o código; **não** autoriza uso ilícito. As restrições legais acima prevalecem
sobre qualquer permissão de uso do software.

<br>

## 👤 Autor

<div align="center">

**Raphael Marques**

[![GitHub](https://img.shields.io/badge/GitHub-raphntc-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/raphntc)

*Profissional de TI com foco em segurança da informação e red teaming.*

<br>

Contribuições que melhorem o valor **educacional e defensivo** do projeto são bem-vindas. ⭐

</div>
