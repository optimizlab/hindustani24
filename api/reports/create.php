<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

if (($_SERVER['REQUEST_METHOD'] ?? '') !== 'POST') {
    json_response(['success' => false, 'error' => 'Method not allowed'], 405);
}

try {
    $data = get_json_input();
    $targetType = trim((string)($data['target_type'] ?? 'post'));
    $targetId = trim((string)($data['target_id'] ?? ''));
    $reason = trim((string)($data['reason'] ?? ''));
    if ($targetId === '' || $reason === '') {
        json_response(['success' => false, 'error' => 'target_id and reason are required'], 400);
    }

    $db = Database::getInstance();
    $table = Database::table('reports');
    $id = generate_id('rep');

    $db->query(
        "INSERT INTO `$table` (id, target_type, target_id, reporter_id, reason) VALUES (:id, :tt, :ti, :ri, :r)",
        [':id' => $id, ':tt' => $targetType, ':ti' => $targetId, ':ri' => $data['reporter_id'] ?? null, ':r' => $reason]
    );

    json_response(['success' => true, 'id' => $id], 201);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
