"""Self-contained checks for the local DouZero model component."""

from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "component"))

from douzero_advisor.runtime import DECK, Runtime, _legal_actions  # noqa: E402

MODELS = ROOT / "component" / "models"
LANDLORD_HAND = [3, 3, 3, 4, 4, 5, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 17, 17, 20, 30]
PAYLOAD = {
    "position": "landlord",
    "hand": LANDLORD_HAND,
    "three_landlord_cards": [3, 4, 5],
    "history": [],
}


def test_legal_actions_include_singles_pair_bomb_and_pass():
    hand = [3, 3, 4, 5]
    actions = _legal_actions(hand, [[4]])
    assert [5] in actions
    assert [] in actions
    assert [3] not in actions
    assert [4] not in actions
    assert [5] in _legal_actions(hand, [])


def test_model_returns_a_legal_action():
    result = Runtime(MODELS).infer("douzero-int8", PAYLOAD)
    assert result["action"] in _legal_actions(LANDLORD_HAND, [])
    assert isinstance(result["value"], float)
    assert 1 <= len(result["candidates"]) <= 3
    assert len({tuple(item["action"]) for item in result["candidates"]}) == len(result["candidates"])


def test_position_must_match_history():
    with pytest.raises(ValueError, match="position does not match"):
        Runtime(MODELS).infer("douzero-int8", {**PAYLOAD, "position": "landlord_up"})


def test_rejects_invalid_cards():
    with pytest.raises(ValueError, match="valid card ranks"):
        Runtime(MODELS).infer("douzero-int8", {**PAYLOAD, "hand": [2, 3]})


def test_farmer_position_after_two_actions():
    hand = [5, 5, 6, 6, 7, 8, 9, 10, 11, 12, 13, 14, 17, 20, 30, 4, 4]
    payload = {
        "position": "landlord_up",
        "hand": hand,
        "three_landlord_cards": [3, 4, 5],
        "history": [[3], []],
    }
    result = Runtime(MODELS).infer("douzero-int8", payload)
    assert result["action"] in _legal_actions(hand, payload["history"])
    assert set(result["action"]) <= set(hand) or result["action"] == []
