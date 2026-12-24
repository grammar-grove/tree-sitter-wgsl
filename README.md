# tree-sitter-wgsl

[![CI](https://github.com/grammar-grove/tree-sitter-wgsl/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-wgsl/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for WGSL, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [szebniok/tree-sitter-wgsl](https://github.com/szebniok/tree-sitter-wgsl) and detached from its fork network. Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Known limitations

- Preprocessors are not part of WGSL: `#import`, `#ifdef` and `#{NAME}` (naga_oil), `{{name}}` placeholders and the
  WESL extensions are errors.
- String literals (the `debugPrintf` extension of naga) are not parsed.
- A template list longer than 2048 characters, or with more than 64 unclosed `<`, is read as comparisons. The limit
  keeps parsing linear.
- Names are not resolved, so unknown types, attributes, address spaces and access modes parse.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream authors' copyright retained. The nested block comment scanner is based on
[tree-sitter-rust](https://github.com/tree-sitter/tree-sitter-rust), the whitespace rule comes from
[tree-sitter-javascript](https://github.com/tree-sitter/tree-sitter-javascript) and `queries/tags.scm` comes from
tree-sitter-language-pack; their copyright lines are in `LICENSE`.
