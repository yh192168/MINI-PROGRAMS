"use strict";
const fs = require("node:fs");
const vm = require("node:vm");
const assert = require("node:assert/strict");

const html = fs.readFileSync("site/shogi.html", "utf8");
const match = html.match(/<script>([\s\S]*?)<\/script>/);
if (!match) throw new Error("inline browser demo script not found");

function element() {
  return {
    value: "", disabled: false, innerHTML: "", textContent: "", className: "",
    scrollTop: 0, children: [], listeners: Object.create(null),
    classList: { add() {}, remove() {}, contains() { return false; } },
    addEventListener(name, callback) { this.listeners[name] = callback; },
    setAttribute() {}, appendChild(child) { this.children.push(child); }, focus() {}
  };
}
const elements = new Map();
const document = {
  getElementById(id) {
    if (!elements.has(id)) elements.set(id, element());
    return elements.get(id);
  },
  createElement() { return element(); }
};
document.getElementById("mode").value = "bot";

const checks = [
  'const start = startPosition();',
  'assert.equal(pseudoMoves(start, 0).length, 30, "start-position pseudo-legal moves");',
  'assert.equal(legalBoardActions(start).length, 30, "start-position legal board moves");',
  'assert.equal(inCheck(start, 0), false, "Black starts outside check");',
  'assert.equal(inCheck(start, 1), false, "White starts outside check");',
  'const first = firstLegalAction(start);',
  'assert.ok(first, "computer has a legal starting move");',
  'const afterFirst = applyAction(start, first);',
  'assert.ok(afterFirst, "first legal move can be applied");',
  'assert.equal(afterFirst.side, 1, "turn changes after a move");',
  'const custom = {board:Array(81).fill(0),hand:[Array(7).fill(0),Array(7).fill(0)],side:0};',
  'custom.board[8*9+4]=piece(0,K.K); custom.board[4]=piece(1,K.K); custom.board[3*9]=piece(0,K.P);',
  'const options=legalBoardActions(custom).filter(a=>a.from===27&&a.to===18);',
  'assert.equal(options.map(a=>String(a.promote)).sort().join(","),"false,true","optional promotion exposes both choices");',
  'custom.hand[0][K.P-1]=1;',
  'assert.equal(dropPseudoLegal(custom,0,K.P,5*9),false,"nifu blocks a pawn drop");',
  'assert.equal(dropPseudoLegal(custom,0,K.P,5*9+1),true,"pawn can be dropped on another file");',
  'assert.equal(dropPseudoLegal(custom,0,K.P,1),false,"pawn cannot be dropped on the last rank");',
  'const pinned={board:Array(81).fill(0),hand:[Array(7).fill(0),Array(7).fill(0)],side:0};',
  'pinned.board[8*9+4]=piece(0,K.K); pinned.board[0]=piece(1,K.K); pinned.board[4]=piece(1,K.R); pinned.board[7*9+4]=piece(0,K.S);',
  'assert.ok(pseudoMoves(pinned,0).some(a=>a.from===67&&a.to===57),"pinned silver has pseudo-legal sideways move");',
  'assert.equal(applyBoardAction(pinned,{type:"move",from:67,to:57,promote:false}),null,"king-safety rejects pinned move");',
  'console.log("Browser demo tests passed: 30 start moves, promotion choices, drops/nifu, and king safety.");'
].join("\n");

vm.runInNewContext(match[1] + "\n" + checks, {
  document, assert, console,
  setTimeout() { return 1; },
  clearTimeout() {}
});
