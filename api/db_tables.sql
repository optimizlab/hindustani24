-- ============================================================
-- Hindustani24 Database Schema (MySQL / MariaDB)
-- Table Prefix: h24_
-- ============================================================

SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

-- ------------------------------------------------------------
-- 1. Categories (h24_categories)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_categories`;
CREATE TABLE `h24_categories` (
  `id` VARCHAR(64) NOT NULL,
  `name_hi` VARCHAR(128) NOT NULL,
  `name_en` VARCHAR(128) NOT NULL,
  `emoji` VARCHAR(16) DEFAULT '📰',
  `sort_order` INT DEFAULT 0,
  `active` TINYINT(1) DEFAULT 1,
  PRIMARY KEY (`id`),
  KEY `idx_h24_categories_active` (`active`, `sort_order`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

INSERT INTO `h24_categories` (`id`, `name_hi`, `name_en`, `emoji`, `sort_order`, `active`) VALUES
('india', 'भारत', 'India', '🇮🇳', 1, 1),
('world', 'दुनिया', 'World', '🌐', 2, 1),
('sports', 'खेल', 'Sports', '🏆', 3, 1),
('entertainment', 'मनोरंजन', 'Entertainment', '🎬', 4, 1),
('business', 'बिज़नेस', 'Business', '📈', 5, 1),
('tech', 'टेक्नोलॉजी', 'Tech', '💻', 6, 1),
('health', 'स्वास्थ्य', 'Health', '❤️', 7, 1),
('education', 'शिक्षा', 'Education', '🎓', 8, 1),
('lifestyle', 'जीवनशैली', 'Lifestyle', '🪷', 9, 1);

-- ------------------------------------------------------------
-- 2. News Sources (h24_sources) - Add your base URIs / RSS here
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_sources`;
CREATE TABLE `h24_sources` (
  `id` VARCHAR(64) NOT NULL,
  `name` VARCHAR(255) NOT NULL,
  `base_uri` VARCHAR(512) NOT NULL,
  `feed_url` VARCHAR(512) DEFAULT NULL,
  `category` VARCHAR(64) DEFAULT 'india',
  `country` CHAR(2) DEFAULT 'IN',
  `language` VARCHAR(8) DEFAULT 'hi',
  `status` VARCHAR(32) DEFAULT 'published',
  `score` DECIMAL(3,2) DEFAULT 1.00,
  `last_crawled` BIGINT DEFAULT NULL,
  `crawl_locked_by` VARCHAR(128) DEFAULT NULL,
  `crawl_locked_until` BIGINT DEFAULT NULL,
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  KEY `idx_h24_sources_status` (`status`),
  KEY `idx_h24_sources_category` (`category`),
  KEY `idx_h24_sources_lang` (`language`),
  CONSTRAINT `fk_h24_sources_category` FOREIGN KEY (`category`) REFERENCES `h24_categories`(`id`) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- ------------------------------------------------------------
-- 3. News Articles (h24_news)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_news`;
CREATE TABLE `h24_news` (
  `id` VARCHAR(64) NOT NULL,
  `title` TEXT NOT NULL,
  `summary` TEXT,
  `content` LONGTEXT,
  `language` VARCHAR(8) DEFAULT 'hi',
  `category` VARCHAR(64) NOT NULL DEFAULT 'india',
  `source_id` VARCHAR(64) DEFAULT NULL,
  `source_name` VARCHAR(255) NOT NULL,
  `source_url` VARCHAR(512) NOT NULL,
  `author` VARCHAR(255) DEFAULT '',
  `image_url` VARCHAR(512) DEFAULT NULL,
  `is_breaking` TINYINT(1) DEFAULT 0,
  `is_hero` TINYINT(1) DEFAULT 0,
  `is_sponsored` TINYINT(1) DEFAULT 0,
  `published_at` BIGINT NOT NULL,
  `status` VARCHAR(32) DEFAULT 'published',
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  `updated_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  KEY `idx_h24_news_published` (`published_at`),
  KEY `idx_h24_news_status_lang` (`status`, `language`),
  KEY `idx_h24_news_category` (`category`),
  KEY `idx_h24_news_breaking` (`is_breaking`, `published_at`),
  FULLTEXT KEY `idx_h24_news_fulltext` (`title`, `summary`, `content`),
  CONSTRAINT `fk_h24_news_category` FOREIGN KEY (`category`) REFERENCES `h24_categories`(`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- ------------------------------------------------------------
-- 4. Video News & Shorts (h24_videos)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_videos`;
CREATE TABLE `h24_videos` (
  `id` VARCHAR(64) NOT NULL,
  `category` VARCHAR(64) NOT NULL DEFAULT 'india',
  `language` VARCHAR(8) DEFAULT 'hi',
  `title` VARCHAR(512) NOT NULL,
  `caption` TEXT,
  `video_url` VARCHAR(512) NOT NULL,
  `thumb_url` VARCHAR(512) DEFAULT NULL,
  `duration` VARCHAR(16) DEFAULT '0:45',
  `views` BIGINT DEFAULT 0,
  `related_article_id` VARCHAR(64) DEFAULT NULL,
  `published_at` BIGINT NOT NULL,
  `status` VARCHAR(32) DEFAULT 'published',
  PRIMARY KEY (`id`),
  KEY `idx_h24_videos_pub` (`published_at`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- ------------------------------------------------------------
-- 5. Users (h24_users)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_users`;
CREATE TABLE `h24_users` (
  `id` VARCHAR(64) NOT NULL,
  `email` VARCHAR(255) NOT NULL,
  `display_name` VARCHAR(255) NOT NULL,
  `photo_url` VARCHAR(512) DEFAULT NULL,
  `phone_number` VARCHAR(32) DEFAULT NULL,
  `city` VARCHAR(128) DEFAULT 'New Delhi',
  `preferred_lang` VARCHAR(8) DEFAULT 'hi',
  `password_hash` VARCHAR(255) NOT NULL,
  `role` VARCHAR(32) DEFAULT 'user',
  `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `updated_at` DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uniq_h24_users_email` (`email`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

INSERT INTO `h24_users` (`id`, `email`, `display_name`, `password_hash`, `role`)
VALUES ('admin_h24_001', 'admin@hindustani24.com', 'Hindustani24 Admin', '$2y$10$32rB21U4mR3lZkC9vK4k6exPjYxN2kE6nJ8u9vB8xZ8nZ9xM0p1qW', 'admin')
ON DUPLICATE KEY UPDATE `role` = 'admin';

-- ------------------------------------------------------------
-- 6. Jobs & Classifieds (h24_classifieds)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_classifieds`;
CREATE TABLE `h24_classifieds` (
  `id` VARCHAR(64) NOT NULL,
  `user_id` VARCHAR(64) DEFAULT NULL,
  `category` VARCHAR(64) NOT NULL,
  `language` VARCHAR(8) DEFAULT 'hi',
  `title` VARCHAR(255) NOT NULL,
  `description` TEXT,
  `price` VARCHAR(64) NOT NULL,
  `location` VARCHAR(128) NOT NULL,
  `seller_name` VARCHAR(128) NOT NULL,
  `is_featured` TINYINT(1) DEFAULT 0,
  `is_verified` TINYINT(1) DEFAULT 0,
  `status` VARCHAR(32) DEFAULT 'published',
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  KEY `idx_h24_classifieds_cat` (`category`, `status`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- ------------------------------------------------------------
-- 7. Community Posts & Polls (h24_community_posts)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_community_posts`;
CREATE TABLE `h24_community_posts` (
  `id` VARCHAR(64) NOT NULL,
  `user_id` VARCHAR(64) DEFAULT NULL,
  `group_name` VARCHAR(128) NOT NULL,
  `language` VARCHAR(8) DEFAULT 'hi',
  `author_name` VARCHAR(128) NOT NULL,
  `body` TEXT NOT NULL,
  `poll_options_json` JSON DEFAULT NULL,
  `likes_count` INT DEFAULT 0,
  `comments_count` INT DEFAULT 0,
  `status` VARCHAR(32) DEFAULT 'published',
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  KEY `idx_h24_comm_group` (`group_name`, `status`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- ------------------------------------------------------------
-- 8. Saved Articles, Comments, Reports & Chat (h24_*)
-- ------------------------------------------------------------
DROP TABLE IF EXISTS `h24_user_saved_articles`;
CREATE TABLE `h24_user_saved_articles` (
  `user_id` VARCHAR(64) NOT NULL,
  `article_id` VARCHAR(64) NOT NULL,
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`user_id`, `article_id`),
  CONSTRAINT `fk_h24_saved_user` FOREIGN KEY (`user_id`) REFERENCES `h24_users`(`id`) ON DELETE CASCADE,
  CONSTRAINT `fk_h24_saved_news` FOREIGN KEY (`article_id`) REFERENCES `h24_news`(`id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DROP TABLE IF EXISTS `h24_comments`;
CREATE TABLE `h24_comments` (
  `id` VARCHAR(64) NOT NULL,
  `article_id` VARCHAR(64) NOT NULL,
  `user_id` VARCHAR(64) NOT NULL,
  `user_name` VARCHAR(255) NOT NULL,
  `text` TEXT NOT NULL,
  `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  KEY `idx_h24_comments_article` (`article_id`),
  CONSTRAINT `fk_h24_comments_article` FOREIGN KEY (`article_id`) REFERENCES `h24_news`(`id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DROP TABLE IF EXISTS `h24_reports`;
CREATE TABLE `h24_reports` (
  `id` VARCHAR(64) NOT NULL,
  `target_type` VARCHAR(32) NOT NULL,
  `target_id` VARCHAR(64) NOT NULL,
  `reporter_id` VARCHAR(64) DEFAULT NULL,
  `reason` VARCHAR(255) NOT NULL,
  `status` VARCHAR(32) DEFAULT 'open',
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DROP TABLE IF EXISTS `h24_chat_messages`;
CREATE TABLE `h24_chat_messages` (
  `id` BIGINT NOT NULL AUTO_INCREMENT,
  `sender_id` VARCHAR(64) NOT NULL,
  `receiver_id` VARCHAR(64) NOT NULL,
  `message` TEXT NOT NULL,
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  KEY `idx_h24_chat_pair` (`sender_id`, `receiver_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

SET FOREIGN_KEY_CHECKS = 1;
