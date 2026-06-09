"""
SENTINEL-ORBIT — Camada Espacial (Visão Computacional)
Detecção de focos de calor / anomalias térmicas em imagem de satélite.

Disciplina: Fase 2/3 Cap 11 — Visão Computacional (segmentação e extração
de features). Usa OpenCV: conversão de espaço de cor, limiarização,
operações morfológicas e detecção de contornos.

Em imagens reais de satélite (ex.: bandas térmicas MODIS/VIIRS do INPE),
focos de queimada aparecem como regiões de alta intensidade. Aqui
detectamos essas regiões e extraímos features (área, centróide, intensidade)
que alimentam o agente de fusão.

Uso:
    python detector_focos.py --imagem caminho/satelite.jpg
    python detector_focos.py --demo        # gera imagem sintética de teste
"""

import argparse
import json
import cv2
import numpy as np


def gerar_imagem_demo(saida="assets/satelite_demo.png"):
    """Gera uma imagem sintética simulando vista de satélite com 2 focos de calor."""
    img = np.zeros((480, 640, 3), dtype=np.uint8)
    # fundo verde-escuro (vegetação) com ruído
    img[:, :] = (35, 70, 30)
    ruido = np.random.randint(0, 25, img.shape, dtype=np.uint8)
    img = cv2.add(img, ruido)
    # foco de calor 1 (grande, intenso) — laranja/branco
    cv2.circle(img, (200, 180), 30, (40, 140, 255), -1)
    cv2.circle(img, (200, 180), 14, (200, 240, 255), -1)
    # foco de calor 2 (menor)
    cv2.circle(img, (470, 320), 18, (30, 120, 250), -1)
    cv2.circle(img, (470, 320), 7, (180, 220, 255), -1)
    img = cv2.GaussianBlur(img, (5, 5), 0)
    cv2.imwrite(saida, img)
    return saida


def detectar_focos(caminho_imagem):
    """
    Retorna lista de focos detectados com features extraídas.
    Pipeline: HSV -> máscara de alta intensidade/calor -> morfologia -> contornos.
    """
    img = cv2.imread(caminho_imagem)
    if img is None:
        raise FileNotFoundError(f"Imagem não encontrada: {caminho_imagem}")

    hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV)

    # Faixa de "calor": tons quentes (vermelho/laranja/amarelo) + alta luminosidade
    # H baixo (vermelho-laranja) OU alta saturação+valor (branco quente)
    mascara_quente = cv2.inRange(hsv, (0, 80, 180), (40, 255, 255))
    mascara_branca = cv2.inRange(hsv, (0, 0, 230), (180, 60, 255))
    mascara = cv2.bitwise_or(mascara_quente, mascara_branca)

    # Limpeza morfológica (remove ruído, fecha buracos)
    kernel = cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (5, 5))
    mascara = cv2.morphologyEx(mascara, cv2.MORPH_OPEN, kernel)
    mascara = cv2.morphologyEx(mascara, cv2.MORPH_CLOSE, kernel)

    contornos, _ = cv2.findContours(mascara, cv2.RETR_EXTERNAL,
                                    cv2.CHAIN_APPROX_SIMPLE)

    focos = []
    saida = img.copy()
    for c in contornos:
        area = cv2.contourArea(c)
        if area < 80:  # ignora ruído residual
            continue
        M = cv2.moments(c)
        if M["m00"] == 0:
            continue
        cx = int(M["m10"] / M["m00"])
        cy = int(M["m01"] / M["m00"])

        # Intensidade média do foco (proxy de temperatura de brilho)
        mask_unico = np.zeros(mascara.shape, dtype=np.uint8)
        cv2.drawContours(mask_unico, [c], -1, 255, -1)
        intensidade = float(cv2.mean(cv2.cvtColor(img, cv2.COLOR_BGR2GRAY),
                                     mask=mask_unico)[0])

        focos.append({
            "centroide": [cx, cy],
            "area_px": round(area, 1),
            "intensidade_brilho": round(intensidade, 1),
        })

        # desenho para o vídeo/dashboard
        cv2.drawContours(saida, [c], -1, (0, 255, 255), 2)
        cv2.circle(saida, (cx, cy), 4, (255, 0, 0), -1)
        cv2.putText(saida, f"FOCO {round(area)}px", (cx - 40, cy - 35),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)

    cv2.imwrite("assets/satelite_detectado.png", saida)

    resultado = {
        "fonte": "camada_espacial_visao_computacional",
        "imagem": caminho_imagem,
        "n_focos": len(focos),
        "focos": focos,
        # confiança da camada espacial: cresce com nº e tamanho dos focos
        "confianca_orbital": min(100, len(focos) * 30 +
                                 int(sum(f["area_px"] for f in focos) / 100)),
    }
    return resultado


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--imagem", help="caminho da imagem de satélite")
    ap.add_argument("--demo", action="store_true",
                    help="gera e analisa imagem sintética")
    args = ap.parse_args()

    if args.demo or not args.imagem:
        caminho = gerar_imagem_demo()
        print(f"[demo] imagem gerada em {caminho}")
    else:
        caminho = args.imagem

    out = detectar_focos(caminho)
    print(json.dumps(out, indent=2, ensure_ascii=False))
    # salva para a camada de fusão consumir
    with open("agent/entrada_orbital.json", "w", encoding="utf-8") as f:
        json.dump(out, f, ensure_ascii=False, indent=2)
