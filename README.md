# topic_qos_playground_cpp

## 概要 / Overview
（日本語）
- ROS2のTopic通信において、QoS設定の違いがメッセージ配送に与える影響を確認するC++サンプルです。

(English)
- A C++ example to explore how different QoS settings affect ROS2 topic communication.

---

## 目的 / Why
（日本語）
- QoS（reliability, depthなど）の基本挙動を整理し、制御系・周期処理での設計判断を説明できるようにするため。

(English)
- To understand QoS behavior and explain design decisions for control and periodic systems.

---

## 環境 / Environment
- ROS 2: Humble（想定）  
- Language: C++

> ※ROS 2 HumbleはリポジトリのTopicsにも付けています。 :contentReference[oaicite:1]{index=1}

---

## 実行方法 / How to run

### Build
```bash
cd ~/ros2_ws
colcon build --packages-select topic_qos_playground_cpp --symlink-install
source install/setup.bash
```

### Run（QoS切替）
Reliable:
```bash
ros2 launch topic_qos_playground_cpp demo.launch.py reliable:=true depth:=10
Best effort:

ros2 launch topic_qos_playground_cpp demo.launch.py reliable:=false depth:=10
```

### 実験 / Experiment
- Subscriberが処理遅延によりPublisherに追いつけない状況を作り、QoSの違い（メッセージ欠落 vs 遅延蓄積）を観測します。

### 実験条件（例）
- Publisher周期: 10ms
- Subscriber処理遅延: 約20ms
- QoSキュー深さ: depth = 1

### 観測結果（要点）
- best_effort
    - ros2 topic hz の値が揺れやすく、受信が間引かれる
    - Subscriberが追いつけない場合、最新データへ即座に切り替わる
- reliable
    - メッセージ欠落は抑えられやすい
    - 条件によっては遅延が蓄積し、ログ出力が遅れてまとめて出るなど「詰まる」方向の挙動が見られる

### 設計メモ / Design Notes
- 制御入力や状態推定など「欠落が致命的な経路」では reliable が有効
- 一方で周期制御では「欠落」より「遅延」の方が危険になる場合があり、用途やシステム特性に応じたQoS選択が重要である

### Related / 関連
Python版: （Day3で作成後にリンク予定）

### Next
- Python版（同一仕様）を作成し、C++/Pythonの実装・挙動の比較を追記
- 欠番検出（連番ギャップ）を追加し、dropをログで可視化
- publish周期・subscriber処理時間をパラメータ化

