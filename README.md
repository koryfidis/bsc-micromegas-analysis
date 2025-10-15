# bsc-micromegas-analysis
ROOT analysis macro for a four-chamber Micromegas (MM) muon telescope, processing strip and cluster data for a Bachelor's thesis.

# Micromegas Muon Analysis (BSc Thesis)

This repository contains the ROOT C++ analysis code (`Ana_4chambers.C`) for processing data from a four-chamber Micromegas (MM) muon telescope. The macro performs strip-level and cluster-level processing on the TTree **`apv_raw`**.

## Analysis Output (Histograms and Plots)

The `Loop()` function generates **29 ROOT Canvases** displaying various performance and physics plots for the four detectors (Tomo 1, 2, 3, and 4), including:

### 1. Detector Performance & Occupancy (Raw Data)
* **Strips per Event:** Histograms showing the number of hits per event (T1, T2, T3, T4).
* **Raw Strip Maps:** Occupancy plots of hit strips across the 768 physical strips for each chamber.
* **Max Strip Charge:** Spectra showing the maximum charge (ADC counts) recorded per hit strip.
* **APV Maps:** Detailed 128-channel occupancy plots for all 24 APV chips (6 per chamber), useful for noise and dead channel identification.

### 2. Cluster Properties (Physics Analysis)
* **Cluster Width:** Distributions of the number of strips in reconstructed clusters (after applying cuts $2 \le \text{Width} < 9$).
* **Clusters per Event:** Distributions showing the multiplicity of reconstructed tracks/clusters per event.
* **Cluster Charge:** Total charge spectra for all reconstructed clusters (after applying the $Q \ge 50$ ADC cut).
* **Leading Cluster Charge:** Charge spectra for the highest-charge cluster in each event.
* **Cluster Position:** Distributions of the weighted charge position of reconstructed clusters across the 768 strips.
