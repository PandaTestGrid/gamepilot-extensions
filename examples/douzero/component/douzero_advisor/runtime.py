"""Local DouZero ONNX advisor for GamePilot's model.infer contract."""

from __future__ import annotations

from collections import Counter
from dataclasses import dataclass
from pathlib import Path
from types import SimpleNamespace
from typing import Any

import numpy as np
import onnxruntime as ort

from . import move_detector as md
from . import move_selector as ms
from .move_generator import MovesGener
from .obs import get_obs

ROLES = ("landlord", "landlord_down", "landlord_up")
RANKS = (3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 17, 20, 30)
DECK = [rank for rank in range(3, 15) for _ in range(4)] + [17, 17, 17, 17, 20, 30]
INITIAL_COUNTS = {"landlord": 20, "landlord_down": 17, "landlord_up": 17}
_MODEL_FILES = {
    "landlord": "landlord.onnx",
    "landlord_up": "landlord_up.onnx",
    "landlord_down": "landlord_down.onnx",
}


def _legal_actions(hand: list[int], history: list[list[int]]) -> list[list[int]]:
    """Mirror DouZero GameEnv.get_legal_card_play_actions()."""
    mg = MovesGener(hand)
    rival_move: list[int] = []
    if history:
        if history[-1]:
            rival_move = list(history[-1])
        elif len(history) >= 2:
            rival_move = list(history[-2])
    rival_type = md.get_move_type(rival_move)
    rival_type_id = rival_type["type"]
    rival_len = rival_type.get("len", 1)
    moves: list[list[int]] = []

    if rival_type_id == md.TYPE_0_PASS:
        moves = mg.gen_moves()
    elif rival_type_id == md.TYPE_1_SINGLE:
        moves = ms.filter_type_1_single(mg.gen_type_1_single(), list(rival_move))
    elif rival_type_id == md.TYPE_2_PAIR:
        moves = ms.filter_type_2_pair(mg.gen_type_2_pair(), list(rival_move))
    elif rival_type_id == md.TYPE_3_TRIPLE:
        moves = ms.filter_type_3_triple(mg.gen_type_3_triple(), list(rival_move))
    elif rival_type_id == md.TYPE_4_BOMB:
        moves = ms.filter_type_4_bomb(
            mg.gen_type_4_bomb() + mg.gen_type_5_king_bomb(), list(rival_move)
        )
    elif rival_type_id == md.TYPE_5_KING_BOMB:
        moves = []
    elif rival_type_id == md.TYPE_6_3_1:
        moves = ms.filter_type_6_3_1(mg.gen_type_6_3_1(), list(rival_move))
    elif rival_type_id == md.TYPE_7_3_2:
        moves = ms.filter_type_7_3_2(mg.gen_type_7_3_2(), list(rival_move))
    elif rival_type_id == md.TYPE_8_SERIAL_SINGLE:
        moves = ms.filter_type_8_serial_single(
            mg.gen_type_8_serial_single(repeat_num=rival_len), list(rival_move)
        )
    elif rival_type_id == md.TYPE_9_SERIAL_PAIR:
        moves = ms.filter_type_9_serial_pair(
            mg.gen_type_9_serial_pair(repeat_num=rival_len), list(rival_move)
        )
    elif rival_type_id == md.TYPE_10_SERIAL_TRIPLE:
        moves = ms.filter_type_10_serial_triple(
            mg.gen_type_10_serial_triple(repeat_num=rival_len), list(rival_move)
        )
    elif rival_type_id == md.TYPE_11_SERIAL_3_1:
        moves = ms.filter_type_11_serial_3_1(
            mg.gen_type_11_serial_3_1(repeat_num=rival_len), list(rival_move)
        )
    elif rival_type_id == md.TYPE_12_SERIAL_3_2:
        moves = ms.filter_type_12_serial_3_2(
            mg.gen_type_12_serial_3_2(repeat_num=rival_len), list(rival_move)
        )
    elif rival_type_id == md.TYPE_13_4_2:
        moves = ms.filter_type_13_4_2(mg.gen_type_13_4_2(), list(rival_move))
    elif rival_type_id == md.TYPE_14_4_22:
        moves = ms.filter_type_14_4_22(mg.gen_type_14_4_22(), list(rival_move))
    else:
        raise ValueError("invalid rival move")

    if rival_type_id not in (md.TYPE_0_PASS, md.TYPE_4_BOMB, md.TYPE_5_KING_BOMB):
        moves = moves + mg.gen_type_4_bomb() + mg.gen_type_5_king_bomb()
    if rival_move:
        moves = moves + [[]]
    for move in moves:
        move.sort()
    return moves


def _cards(value: Any, name: str) -> list[int]:
    if not isinstance(value, list) or any(type(card) is not int or card not in RANKS for card in value):
        raise ValueError(f"{name} must be a list of valid card ranks")
    counts = Counter(value)
    for rank, count in counts.items():
        limit = 1 if rank >= 20 else 4
        if count > limit:
            raise ValueError(f"{name} exceeds deck multiplicity")
    return sorted(value)


def _input(payload: Any) -> tuple[str, list[int], list[list[int]]]:
    if not isinstance(payload, dict) or set(payload) != {
        "position",
        "hand",
        "three_landlord_cards",
        "history",
    }:
        raise ValueError("input requires position, hand, three_landlord_cards and history")
    position = payload["position"]
    if position not in ROLES:
        raise ValueError("invalid position")
    hand = _cards(payload["hand"], "hand")
    _cards(payload["three_landlord_cards"], "three_landlord_cards")
    history = payload["history"]
    if not isinstance(history, list):
        raise ValueError("history must be a list")
    plays = [_cards(action, "history action") for action in history]
    if position != ROLES[len(plays) % 3]:
        raise ValueError("position does not match the next turn")
    if len(hand) != INITIAL_COUNTS[position] - sum(len(play) for role in ROLES if role == position for play in plays[ROLES.index(role)::3]):
        raise ValueError("hand does not match history")
    return position, hand, plays


def _infoset(position: str, hand: list[int], plays: list[list[int]]) -> SimpleNamespace:
    played = {role: [] for role in ROLES}
    last_move_dict = {role: [] for role in ROLES}
    counts_left = dict(INITIAL_COUNTS)
    bomb_num = 0
    for index, action in enumerate(plays):
        role = ROLES[index % 3]
        played[role].extend(action)
        last_move_dict[role] = list(action)
        counts_left[role] -= len(action)
        if md.get_move_type(action)["type"] in (md.TYPE_4_BOMB, md.TYPE_5_KING_BOMB):
            bomb_num += 1
    if counts_left[position] != len(hand):
        raise ValueError("hand does not match history")

    remaining = Counter(DECK)
    remaining.subtract(hand)
    for action in plays:
        remaining.subtract(action)
    if any(count < 0 for count in remaining.values()):
        raise ValueError("history and hand exceed the deck")
    other_hand = [rank for rank, count in sorted(remaining.items()) for _ in range(count)]

    if plays:
        if plays[-1]:
            last_move = list(plays[-1])
        elif len(plays) >= 2:
            last_move = list(plays[-2])
        else:
            last_move = []
    else:
        last_move = []

    return SimpleNamespace(
        player_position=position,
        player_hand_cards=hand,
        num_cards_left_dict=counts_left,
        three_landlord_cards=[],
        card_play_action_seq=plays,
        other_hand_cards=other_hand,
        legal_actions=_legal_actions(hand, plays),
        last_move=last_move,
        last_two_moves=[list(action) for action in plays[-2:]],
        last_move_dict=last_move_dict,
        played_cards=played,
        all_handcards={},
        last_pid=position,
        bomb_num=bomb_num,
    )


class Runtime:
    def __init__(self, models: Path | str):
        self._models = Path(models)
        self._sessions: dict[str, ort.InferenceSession] = {}

    def _session(self, position: str) -> ort.InferenceSession:
        if position not in self._sessions:
            path = self._models / _MODEL_FILES[position]
            if not path.is_file():
                raise ValueError(f"missing model: {path.name}")
            self._sessions[position] = ort.InferenceSession(
                str(path), providers=["CPUExecutionProvider"]
            )
        return self._sessions[position]

    def infer(self, model: str, payload: Any) -> dict[str, Any]:
        del model  # One component serves all three position heads.
        position, hand, history = _input(payload)
        infoset = _infoset(position, hand, history)
        observation = get_obs(infoset)
        session = self._session(position)
        values = session.run(
            ["values"],
            {"z": observation["z_batch"].astype(np.float32), "x": observation["x_batch"].astype(np.float32)},
        )[0].reshape(-1)
        if not len(values) or len(values) != len(infoset.legal_actions):
            raise ValueError("model returned an unexpected candidate count")
        order = np.argsort(-values, kind="stable")
        best = int(order[0])
        candidates = []
        seen = set()
        for index in order:
            action = list(infoset.legal_actions[int(index)])
            key = tuple(action)
            if key in seen:
                continue
            seen.add(key)
            candidates.append({"action": action, "value": float(values[int(index)])})
            if len(candidates) == 3:
                break
        return {
            "action": candidates[0]["action"],
            "value": candidates[0]["value"],
            "candidates": candidates,
        }
