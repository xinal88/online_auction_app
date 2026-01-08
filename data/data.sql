-- ============================
-- TRUNCATE ALL TABLES (Clear old data)
-- ============================
TRUNCATE TABLE notifications CASCADE;
TRUNCATE TABLE activity_logs CASCADE;
TRUNCATE TABLE chat_messages CASCADE;
TRUNCATE TABLE bids CASCADE;
TRUNCATE TABLE user_rooms CASCADE;
TRUNCATE TABLE auction_items CASCADE;
TRUNCATE TABLE auction_rooms CASCADE;
TRUNCATE TABLE users CASCADE;

-- Reset sequences
ALTER SEQUENCE users_user_id_seq RESTART WITH 1;
ALTER SEQUENCE auction_rooms_room_id_seq RESTART WITH 1;
ALTER SEQUENCE auction_items_item_id_seq RESTART WITH 1;
ALTER SEQUENCE bids_bid_id_seq RESTART WITH 1;
ALTER SEQUENCE chat_messages_message_id_seq RESTART WITH 1;
ALTER SEQUENCE activity_logs_log_id_seq RESTART WITH 1;
ALTER SEQUENCE notifications_notification_id_seq RESTART WITH 1;

-- ============================
-- Insert Users
-- ============================
INSERT INTO users (username, password_hash, email, bank_account, bank_name, balance)
VALUES
('alice', 'pass123', 'alice@example.com', '001', 'Vietcombank', 50000000),
('bob', 'pass123', 'bob@example.com', '002', 'Techcombank', 30000000),
('charlie', 'pass123', 'charlie@example.com', '003', 'MB Bank', 15000000),
('david', 'pass123', 'david@example.com', '004', 'Vietinbank', 8000000),
('emma', 'pass123', 'emma@example.com', '005', 'VPBank', 12000000),
('frank', 'pass123', 'frank@example.com', '006', 'BIDV', 9500000),
('hannah', 'pass123', 'hannah@example.com', '007', 'ACB', 3000000),
('ian', 'pass123', 'ian@example.com', '008', 'BIDV', 6000000),
('julia', 'pass123', 'julia@example.com', '009', 'Techcombank', 42000000),
('kevin', 'pass123', 'kevin@example.com', '010', 'Vietcombank', 20000000);

-- ============================
-- Insert Auction Rooms
-- ============================
INSERT INTO auction_rooms (room_name, created_by, description, room_type, pin)
VALUES
('Alice Electronics Store', 1, 'Premium phones, laptops, and gadgets', 'public', NULL),
('Luxury Items by Bob', 2, 'Jewelry and watches', 'private', '123456'),
('Vintage Collection', 3, 'Antiques and collectibles', 'public', NULL),
('Alice Fashion Corner', 1, 'Designer clothes and accessories', 'public', NULL);

-- ============================
-- Insert Items (with image URLs)
-- ============================
INSERT INTO auction_items (room_id, item_name, description, starting_price, current_price, buy_now_price, auction_duration, status, created_by, queue_position, image_url)
VALUES
-- Room 1: Alice Electronics Store (Alice's room)
(1, 'iPhone 15 Pro Max', 'Brand new 256GB, Space Black', 25000000, 28000000, 35000000, 1800, 'available', 1, 1, 'https://images.unsplash.com/photo-1592286927505-2fd0d5e2f6c0?w=400'),
(1, 'MacBook Pro M3', '16-inch, 32GB RAM, 1TB SSD', 45000000, 48000000, 60000000, 1800, 'available', 1, 2, 'https://images.unsplash.com/photo-1517336714731-489689fd1ca8?w=400'),
(1, 'iPad Air 2024', '11-inch, WiFi + Cellular, 256GB', 15000000, 16500000, 20000000, 1800, 'available', 1, 3, 'https://images.unsplash.com/photo-1544244015-0df4b3ffc6b0?w=400'),
(1, 'AirPods Pro 2', 'USB-C, Active Noise Cancellation', 5000000, 5500000, 7000000, 1800, 'available', 1, 4, 'https://images.unsplash.com/photo-1606841837239-c5a1a4a07af7?w=400'),
(1, 'Apple Watch Ultra 2', 'Titanium, GPS + Cellular', 18000000, 19000000, 24000000, 1800, 'available', 1, 5, 'https://images.unsplash.com/photo-1579586337278-3befd40fd17a?w=400'),

-- Room 2: Luxury Items by Bob
(2, 'Rolex Submariner', 'Luxury dive watch, stainless steel', 200000000, 220000000, 280000000, 3600, 'available', 2, 1, 'https://images.unsplash.com/photo-1523170335258-f5ed11844a49?w=400'),
(2, 'Diamond Ring 2ct', '18K white gold, VS1 clarity', 80000000, 85000000, 120000000, 3600, 'available', 2, 2, 'https://images.unsplash.com/photo-1605100804763-247f67b3557e?w=400'),
(2, 'Cartier Love Bracelet', '18K rose gold', 35000000, 38000000, 50000000, 3600, 'available', 2, 3, 'https://images.unsplash.com/photo-1611591437281-460bfbe1220a?w=400'),

-- Room 3: Vintage Collection
(3, 'Leica M6 Camera', 'Film camera from 1984, mint condition', 25000000, 28000000, 35000000, 3600, 'available', 3, 1, 'https://images.unsplash.com/photo-1526170375885-4d8ecf77b99f?w=400'),
(3, 'Vintage Omega Watch', 'Seamaster from 1960s', 15000000, 17000000, 22000000, 3600, 'available', 3, 2, 'https://images.unsplash.com/photo-1547996160-81dfa63595aa?w=400'),

-- Room 4: Alice Fashion Corner (Alice's second room)
(4, 'Gucci Handbag', 'Marmont medium shoulder bag', 35000000, 38000000, 50000000, 1800, 'available', 1, 1, 'https://images.unsplash.com/photo-1584917865442-de89df76afd3?w=400'),
(4, 'Chanel Classic Flap', 'Medium size, lambskin leather', 120000000, 125000000, 150000000, 1800, 'available', 1, 2, 'https://images.unsplash.com/photo-1590874103328-eac38a683ce7?w=400'),
(4, 'Louis Vuitton Neverfull', 'MM size, monogram canvas', 28000000, 30000000, 38000000, 1800, 'available', 1, 3, 'https://images.unsplash.com/photo-1584917865442-de89df76afd3?w=400');

-- ============================
-- Insert User Rooms (One room per user constraint)
-- ============================
INSERT INTO user_rooms (user_id, room_id, joined_at, is_active)
VALUES
-- Alice's rooms
(1, 1, NOW() - INTERVAL '2 HOURS', true),
(1, 4, NOW() - INTERVAL '1 HOUR', true),
-- Other users in Alice's Electronics room
(2, 1, NOW() - INTERVAL '1 HOUR 30 MINUTES', true),
(3, 1, NOW() - INTERVAL '1 HOUR', true),
(4, 1, NOW() - INTERVAL '45 MINUTES', true),
(5, 1, NOW() - INTERVAL '30 MINUTES', true),
-- Users in Bob's Luxury room
(6, 2, NOW() - INTERVAL '2 HOURS', true),
(7, 2, NOW() - INTERVAL '1 HOUR 45 MINUTES', true),
(8, 2, NOW() - INTERVAL '1 HOUR 30 MINUTES', true),
-- Users in Vintage room
(9, 3, NOW() - INTERVAL '1 HOUR', true),
(10, 3, NOW() - INTERVAL '45 MINUTES', true);

-- ============================
-- Insert Bids
-- ============================
INSERT INTO bids (bid_amount, item_id, user_id, bid_time)
VALUES
-- Bids on Alice's iPhone 15 Pro Max (item 1)
(26000000, 1, 2, NOW() - INTERVAL '1 HOUR 20 MINUTES'),
(27000000, 1, 3, NOW() - INTERVAL '1 HOUR 10 MINUTES'),
(28000000, 1, 4, NOW() - INTERVAL '1 HOUR'),
-- Bids on Alice's MacBook Pro M3 (item 2)
(46000000, 2, 2, NOW() - INTERVAL '50 MINUTES'),
(47000000, 2, 5, NOW() - INTERVAL '40 MINUTES'),
(48000000, 2, 3, NOW() - INTERVAL '30 MINUTES'),
-- Bids on Alice's iPad Air (item 3)
(16000000, 3, 4, NOW() - INTERVAL '25 MINUTES'),
(16500000, 3, 5, NOW() - INTERVAL '20 MINUTES'),
-- Bids on Alice's AirPods Pro 2 (item 4)
(5200000, 4, 2, NOW() - INTERVAL '15 MINUTES'),
(5500000, 4, 3, NOW() - INTERVAL '10 MINUTES'),
-- Bids on Alice's Apple Watch Ultra 2 (item 5)
(18500000, 5, 4, NOW() - INTERVAL '8 MINUTES'),
(19000000, 5, 5, NOW() - INTERVAL '5 MINUTES'),
-- Bids on Bob's Rolex (item 6)
(210000000, 6, 7, NOW() - INTERVAL '1 HOUR 30 MINUTES'),
(220000000, 6, 8, NOW() - INTERVAL '1 HOUR'),
-- Bids on Bob's Diamond Ring (item 7)
(82000000, 7, 6, NOW() - INTERVAL '45 MINUTES'),
(85000000, 7, 7, NOW() - INTERVAL '30 MINUTES'),
-- Bids on Vintage items
(26000000, 9, 9, NOW() - INTERVAL '40 MINUTES'),
(28000000, 9, 10, NOW() - INTERVAL '30 MINUTES'),
(16000000, 10, 9, NOW() - INTERVAL '25 MINUTES'),
(17000000, 10, 10, NOW() - INTERVAL '20 MINUTES');

-- ============================
-- Insert Chat Messages
-- ============================
INSERT INTO chat_messages (room_id, user_id, message)
VALUES
-- Chat in Alice's Electronics room
(1, 2, 'Wow! Great collection of Apple products!'),
(1, 3, 'I am interested in the MacBook Pro'),
(1, 4, 'Is the iPhone still available?'),
(1, 1, 'Yes! All items are available. Happy bidding!'),
(1, 5, 'What is the condition of the iPad?'),
(1, 1, 'All items are brand new, sealed in box'),
-- Chat in Bob's Luxury room
(2, 6, 'Beautiful Rolex!'),
(2, 7, 'Interested in the diamond ring'),
(2, 2, 'These are authentic pieces, right?'),
-- Chat in Alice's Fashion room
(4, 1, 'Welcome to my fashion corner! All designer items are authentic with certificates');

-- ============================
-- Insert Activity Logs
-- ============================
INSERT INTO activity_logs (user_id, action, details)
VALUES
(1, 'USER_LOGIN', 'Login successful'),
(1, 'ROOM_CREATE', 'Created room: Alice Electronics Store'),
(1, 'ROOM_CREATE', 'Created room: Alice Fashion Corner'),
(1, 'ITEM_CREATE', 'Created item: iPhone 15 Pro Max'),
(1, 'ITEM_CREATE', 'Created item: MacBook Pro M3'),
(1, 'ITEM_CREATE', 'Created item: iPad Air 2024'),
(1, 'ITEM_CREATE', 'Created item: AirPods Pro 2'),
(1, 'ITEM_CREATE', 'Created item: Apple Watch Ultra 2'),
(1, 'ITEM_CREATE', 'Created item: Gucci Handbag'),
(1, 'ITEM_CREATE', 'Created item: Chanel Classic Flap'),
(1, 'ITEM_CREATE', 'Created item: Louis Vuitton Neverfull'),
(2, 'USER_LOGIN', 'Login successful'),
(2, 'BID_PLACED', 'Placed bid on iPhone 15 Pro Max: 26000000 VND'),
(3, 'USER_LOGIN', 'Login successful'),
(3, 'BID_PLACED', 'Placed bid on MacBook Pro M3: 48000000 VND'),
(4, 'BID_PLACED', 'Placed bid on iPhone 15 Pro Max: 28000000 VND'),
(5, 'DEPOSIT', 'Deposited 20000000 VND to account');

-- ============================
-- Reset Serial Sequences
-- ============================
SELECT setval(pg_get_serial_sequence('users', 'user_id'), (SELECT MAX(user_id) FROM users));
SELECT setval(pg_get_serial_sequence('auction_rooms', 'room_id'), (SELECT MAX(room_id) FROM auction_rooms));
SELECT setval(pg_get_serial_sequence('auction_items', 'item_id'), (SELECT MAX(item_id) FROM auction_items));
SELECT setval(pg_get_serial_sequence('bids', 'bid_id'), (SELECT MAX(bid_id) FROM bids));
SELECT setval(pg_get_serial_sequence('chat_messages', 'message_id'), (SELECT MAX(message_id) FROM chat_messages));
SELECT setval(pg_get_serial_sequence('activity_logs', 'log_id'), (SELECT MAX(log_id) FROM activity_logs));

-- ============================
-- Insert Sample Notifications
-- ============================
INSERT INTO notifications (user_id, type, title, message, item_id, room_id, is_read)
VALUES
-- Notifications for Alice (seller notifications)
(1, 'sold', 'Item Activity', 'New bid placed on your iPhone 15 Pro Max', 1, 1, false),
(1, 'sold', 'Item Activity', 'New bid placed on your MacBook Pro M3', 2, 1, false),
(1, 'room_update', 'Room Update', 'New user joined your Electronics Store', NULL, 1, false),
-- Notifications for bidders (outbid notifications)
(2, 'outbid', 'You have been outbid!', 'Someone placed a higher bid on iPhone 15 Pro Max', 1, 1, false),
(3, 'outbid', 'You have been outbid!', 'Someone placed a higher bid on iPhone 15 Pro Max', 1, 1, false),
(2, 'outbid', 'You have been outbid!', 'Someone placed a higher bid on MacBook Pro M3', 2, 1, false),
-- Welcome/info notifications using room_update type
(1, 'room_update', 'Welcome!', 'Welcome to the auction platform, Alice!', NULL, NULL, true),
(2, 'room_update', 'Welcome!', 'Welcome to the auction platform, Bob!', NULL, NULL, true);

-- Reset notification sequence
SELECT setval(pg_get_serial_sequence('notifications', 'notification_id'), (SELECT MAX(notification_id) FROM notifications));
