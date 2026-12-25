# tree-sitter-gn

[![CI](https://github.com/grammar-grove/tree-sitter-gn/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-gn/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for GN, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Imported with its history from [tree-sitter-grammars/tree-sitter-gn](https://github.com/tree-sitter-grammars/tree-sitter-gn). Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Limitations

- The grammar accepts more than GN does, for example a statement that is a bare expression. So `a-1`, which GN
  tokenizes as `a` then `-1` and rejects, parses here as two statements.
- Recovery from thousands of unfinished statements in a row, such as `x = a + x = a + ...`, takes seconds.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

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

[MIT](LICENSE), with the upstream authors' copyright retained.
