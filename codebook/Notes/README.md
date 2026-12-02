# Data Structures: Contest Guide and Code Review

[Read the 31-page PDF](Data_Structures_Contest_Guide.pdf).

The guide covers all 24 active Data Structure topics at
[`b3b9d10`](https://github.com/MJ5aif/cdfmn/tree/b3b9d10760c306b90e2f139b07d33750b0ec8faf).
Each topic explains its purpose, complexity, declaration, contest workflow,
suitable problem types, and source-specific correctness conditions. Teaching
examples and repairs are identified separately from the original code.

- `Data_Structures_Contest_Guide.tex` and `topics/`: editable LaTeX source.
- `review_checks.py`: 34 reproducible checks across all 24 files.
- `review_results.json`: source hashes, compiler, results, and adaptation notes.

Expected compile failures and wrong-answer reproductions are findings, not
evidence that those snippets are safe. In particular, read the persistent lazy,
2D segment-tree, treap, LCT, and wavelet sections before using them. The original
library files were not modified for this review.

## Reproduce

Run from this directory in a Git checkout containing the pinned commit:

```sh
python3 review_checks.py
latexmk -xelatex -interaction=nonstopmode -outdir=/tmp/cdfmn-ds-guide \
  Data_Structures_Contest_Guide.tex
```

Checks require GNU G++ with PBDS (`g++-15` by default; override with
`--compiler /path/to/g++`). The PDF needs XeLaTeX and the existing bundled fonts
in `../fonts/JetBrainsMono/`. No new LaTeX packages or Python dependencies were
added for the delivered guide or check runner.

This guide is a separate reviewed snapshot. The main codebook workflow does
not regenerate its prose automatically when a library snippet changes.

## Numerical Algorithms: Contest Guide and Code Review

[Read the Numerical PDF](Numerical_Contest_Guide.pdf).

The matching guide covers all five active Numerical topics at
[`a5acad6`](https://github.com/MJ5aif/cdfmn/tree/a5acad6dc854e37164d1c8e22f918052503454d0):
FFT, NTT, FWHT, GCD/LCM convolution, and Berlekamp–Massey with kth-term evaluation.
Each includes purpose, complexity, declarations, contest use, problem types,
worked examples, and source-specific correctness findings.

- `Numerical_Contest_Guide.tex` and `numerical-topics/`: editable LaTeX source.
- `numerical_review_checks.py`: 18 reproducible checks across all five topics.
- `numerical_review_results.json`: hashes, compiler, adaptations, and findings.

Run from this directory:

```sh
python3 numerical_review_checks.py
latexmk -xelatex -interaction=nonstopmode -outdir=/tmp/cdfmn-numerical-guide \
  Numerical_Contest_Guide.tex
```

The runner uses GNU G++ 15.2, bounds assertions, and `-ftrapv` for selected
overflow reproductions. Two compile failures and five runtime failures are
expected findings. Original code, completed NTT helpers, selected OR/XOR/LCM
alternatives, and the existing modular-type dependency are identified separately.
The original Numerical library is unchanged. This is also a separate snapshot;
it is not regenerated automatically by the main codebook workflow.
