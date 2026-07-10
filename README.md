# ERC Decoder

Generates the 8 digit unlock code with the 16 digit emergency release code(erc) for japanese toyota car radios.

## Installation

```sh
git clone https://github.com/stvnhu/erc-decoder.git

cd erc-decoder

make
```

Change CC in Makefile to your c compiler before running make.

## Usage

```sh
./main <16 digit code>
```