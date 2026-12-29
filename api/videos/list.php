<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $db = Database::getInstance();
    $table = Database::table('videos');
    [$page, $limit, $offset] = get_pagination_params();

    $where = ["status = 'published'"];
    $params = [];
    if (!empty($_GET['category'])) {
        $where[] = 'category = :category';
        $params[':category'] = $_GET['category'];
    }
    if (!empty($_GET['language'])) {
        $where[] = 'language = :language';
        $params[':language'] = $_GET['language'];
    }

    $sql = "SELECT id, category, language, title, caption, video_url, thumb_url, duration, views, related_article_id, published_at
            FROM `$table` WHERE " . implode(' AND ', $where) . " ORDER BY published_at DESC LIMIT :limit OFFSET :offset";
    $stmt = $db->getPDO()->prepare($sql);
    foreach ($params as $k => $v) {
        $stmt->bindValue($k, $v);
    }
    $stmt->bindValue(':limit', $limit, PDO::PARAM_INT);
    $stmt->bindValue(':offset', $offset, PDO::PARAM_INT);
    $stmt->execute();

    json_response(['success' => true, 'page' => $page, 'videos' => $stmt->fetchAll()]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
