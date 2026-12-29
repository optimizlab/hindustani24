<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $db = Database::getInstance();
    $table = Database::table('community_posts');
    [$page, $limit, $offset] = get_pagination_params();

    $sql = "SELECT id, group_name, language, author_name, body, poll_options_json, likes_count, comments_count, created_at
            FROM `$table` WHERE status = 'published' ORDER BY created_at DESC LIMIT :limit OFFSET :offset";
    $stmt = $db->getPDO()->prepare($sql);
    $stmt->bindValue(':limit', $limit, PDO::PARAM_INT);
    $stmt->bindValue(':offset', $offset, PDO::PARAM_INT);
    $stmt->execute();

    json_response(['success' => true, 'page' => $page, 'posts' => $stmt->fetchAll()]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
