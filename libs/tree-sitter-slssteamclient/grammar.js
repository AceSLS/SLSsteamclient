/**
 * @file Slssteamclient grammar for tree-sitter
 * @author AceSLS
 * @license AGPL 3.0
 */

/// <reference types="tree-sitter-cli/dsl" />
// @ts-check

export default grammar({
  name: "slssteamclient",
  //extras: $ => [/[\n\r]/],

  rules: {

    source_file: $ => repeat1(choice(
      prec(2, $.statement),
      prec(5, $.grep)
    )),

    whitespace: $ => /\s/,

    grep: $ => token(seq("~", /[^\n~]+/)),

    statement: $ => choice($._statement, $._statement_quoted, $._statement_quoted_single),
    _statement_quoted: $ => token(seq(
        '"',
      repeat(choice(
        /[^"\\]/,
        /\\./
      )),
      '"'
    )),
    _statement_quoted_single: $ => seq(
        "'",
      repeat(choice(
        /[^"\\]/,
        /\\./
      )),
      "'"
    ),
    //Do not classify greps as statements
    _statement: $ => /[^\s~]+/
  }
});
