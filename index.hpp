
<!DOCTYPE html>
<html lang="ja">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Seminar Box — ゼミ質問ボックス</title>
    <!-- Tailwind CSS -->
    <script src="https://cdn.tailwindcss.com"></script>
    <!-- Inter & Noto Sans JP Fonts -->
    <link rel="preconnect" href="https://fonts.googleapis.com">
    <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&family=Noto+Sans+JP:wght@300;400;500;600;700&display=swap" rel="stylesheet">
    
    <script>
        tailwind.config = {
            theme: {
                extend: {
                    fontFamily: {
                        sans: ['-apple-system', 'BlinkMacSystemFont', '"SF Pro Display"', '"Inter"', '"Noto Sans JP"', '"Hiragino Sans"', 'sans-serif'],
                    },
                    boxShadow: {
                        'glass': '0 8px 32px rgba(31, 38, 135, 0.06), inset 0 1px 1px rgba(255, 255, 255, 0.85)',
                        'glass-hover': '0 14px 40px rgba(31, 38, 135, 0.09), inset 0 1px 1px rgba(255, 255, 255, 0.95)',
                        'glass-sm': '0 4px 16px rgba(31, 38, 135, 0.05), inset 0 1px 0 rgba(255, 255, 255, 0.8)',
                        'pickup': '0 8px 32px rgba(0, 122, 255, 0.12), inset 0 1px 1px rgba(255, 255, 255, 0.9)',
                    }
                }
            }
        }
    </script>

    <style>
        /* Apple Liquid Glass / Glassmorphism Styling */
        body {
            background-color: #f2f4f8;
            color: #1d1d1f;
            -webkit-font-smoothing: antialiased;
            -moz-osx-font-smoothing: grayscale;
            overflow-x: hidden;
        }

        /* 穏やかに揺らぐApple風の背景メッシュグラデーション */
        .ambient-bg {
            position: fixed;
            inset: 0;
            z-index: -1;
            background: 
                radial-gradient(circle at 15% 15%, rgba(190, 220, 255, 0.75) 0%, transparent 45%),
                radial-gradient(circle at 85% 20%, rgba(225, 210, 255, 0.65) 0%, transparent 45%),
                radial-gradient(circle at 50% 85%, rgba(200, 238, 255, 0.6) 0%, transparent 50%),
                radial-gradient(circle at 80% 80%, rgba(255, 224, 235, 0.5) 0%, transparent 45%),
                linear-gradient(180deg, #f5f7fb 0%, #eef2f9 100%);
            animation: ambientShift 18s ease-in-out infinite alternate;
        }

        @keyframes ambientShift {
            0% { transform: scale(1) translate(0, 0); }
            100% { transform: scale(1.06) translate(-1%, 1.5%); }
        }

        /* すりガラスパネル */
        .glass-panel {
            background: rgba(255, 255, 255, 0.58);
            backdrop-filter: blur(28px) saturate(180%);
            -webkit-backdrop-filter: blur(28px) saturate(180%);
            border: 1px solid rgba(255, 255, 255, 0.75);
        }

        .glass-panel-strong {
            background: rgba(255, 255, 255, 0.72);
            backdrop-filter: blur(36px) saturate(200%);
            -webkit-backdrop-filter: blur(36px) saturate(200%);
            border: 1px solid rgba(255, 255, 255, 0.88);
        }

        .glass-input {
            background: rgba(255, 255, 255, 0.45);
            backdrop-filter: blur(12px);
            -webkit-backdrop-filter: blur(12px);
            border: 1px solid rgba(255, 255, 255, 0.7);
            transition: all 0.25s cubic-bezier(0.25, 0.8, 0.25, 1);
        }

        .glass-input:focus {
            background: rgba(255, 255, 255, 0.82);
            border-color: rgba(0, 113, 227, 0.45);
            box-shadow: 0 0 0 4px rgba(0, 113, 227, 0.1);
            outline: none;
        }

        /* ピックアップされたカードの繊細な青い光沢 */
        .glass-pickup {
            background: linear-gradient(135deg, rgba(255, 255, 255, 0.72) 0%, rgba(235, 246, 255, 0.65) 100%);
            border: 1px solid rgba(0, 122, 255, 0.28);
        }

        /* iOS風トグルスイッチ */
        .ios-switch {
            position: relative;
            width: 44px;
            height: 26px;
            background: rgba(120, 120, 128, 0.2);
            border-radius: 9999px;
            transition: background-color 0.25s ease;
            cursor: pointer;
            flex-shrink: 0;
        }

        .ios-switch[data-checked="true"] {
            background: #0071e3;
        }

        .ios-switch-thumb {
            position: absolute;
            top: 2px;
            left: 2px;
            width: 22px;
            height: 22px;
            background: #ffffff;
            border-radius: 50%;
            box-shadow: 0 2px 6px rgba(0, 0, 0, 0.16);
            transition: transform 0.25s cubic-bezier(0.34, 1.56, 0.64, 1);
        }

        .ios-switch[data-checked="true"] .ios-switch-thumb {
            transform: translateX(18px);
        }

        /* フェードインアニメーション */
        @keyframes fadeUp {
            from {
                opacity: 0;
                transform: translateY(12px) scale(0.99);
            }
            to {
                opacity: 1;
                transform: translateY(0) scale(1);
            }
        }

        .animate-fade-up {
            animation: fadeUp 0.4s cubic-bezier(0.16, 1, 0.3, 1) forwards;
        }

        /* スクロールバーの最小化 */
        ::-webkit-scrollbar {
            width: 6px;
        }
        ::-webkit-scrollbar-track {
            background: transparent;
        }
        ::-webkit-scrollbar-thumb {
            background: rgba(0, 0, 0, 0.12);
            border-radius: 9999px;
        }
    </style>
</head>
<body class="min-h-screen flex flex-col selection:bg-blue-500/20 selection:text-blue-900">

    <!-- 背景のアンビエントグラデーション -->
    <div class="ambient-bg" aria-hidden="true"></div>

    <!-- トースト通知コンテナ -->
    <div id="toast-container" class="fixed bottom-6 left-1/2 -translate-x-1/2 z-50 flex flex-col gap-2 pointer-events-none w-[90%] max-w-sm"></div>

    <!-- =========================================================
         画像拡大プレビューモーダル（ライトボックス）
         ========================================================= -->
    <div id="image-lightbox" onclick="closeLightbox()" class="hidden fixed inset-0 z-50 flex items-center justify-center p-4 bg-slate-950/60 backdrop-blur-md transition-opacity duration-200 cursor-zoom-out">
        <button type="button" onclick="closeLightbox()" class="absolute top-5 right-5 w-10 h-10 rounded-full bg-white/20 hover:bg-white/30 text-white flex items-center justify-center backdrop-blur-md transition-colors cursor-pointer" aria-label="閉じる">
            <svg class="w-5 h-5" fill="none" stroke="currentColor" stroke-width="2" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" d="M6 18L18 6M6 6l12 12"/></svg>
        </button>
        <img id="lightbox-img" src="" alt="拡大画像" onclick="event.stopPropagation()" class="max-w-full max-h-[85vh] rounded-2xl shadow-2xl object-contain cursor-default animate-fade-up">
    </div>

    <!-- =========================================================
         起動時ローディング画面（自動ログイン確認中）
         ========================================================= -->
    <div id="loading-screen" class="fixed inset-0 z-50 flex flex-col items-center justify-center p-4 bg-slate-900/5 backdrop-blur-md transition-opacity duration-300">
        <div class="glass-panel-strong shadow-glass rounded-[28px] px-8 py-7 flex flex-col items-center gap-3.5 animate-fade-up">
            <div class="w-9 h-9 rounded-full border-[2.5px] border-[#0071e3]/20 border-t-[#0071e3] animate-spin"></div>
            <p class="text-sm font-medium text-slate-600">ゼミのデータを読み込み中...</p>
        </div>
    </div>

    <!-- =========================================================
         初回ログイン / アカウント設定モーダル
         ========================================================= -->
    <div id="auth-modal" class="hidden fixed inset-0 z-40 flex items-center justify-center p-4 bg-slate-900/10 backdrop-blur-md transition-opacity duration-300">
        <div class="glass-panel-strong shadow-glass w-full max-w-md rounded-[28px] p-7 sm:p-9 animate-fade-up relative">
            <!-- 閉じるボタン（すでにアカウントがある場合のみ表示） -->
            <button id="close-auth-btn" onclick="closeAuthModal()" class="hidden absolute top-5 right-5 w-8 h-8 rounded-full bg-black/5 hover:bg-black/10 flex items-center justify-center text-slate-500 transition-colors" aria-label="閉じる">
                <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="2" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" d="M6 18L18 6M6 6l12 12"/></svg>
            </button>

            <div class="text-center mb-7">
                <!-- シンプルなガラスアイコン -->
                <div class="w-14 h-14 mx-auto mb-4 rounded-2xl bg-gradient-to-br from-white/90 to-white/40 border border-white/80 shadow-glass-sm flex items-center justify-center text-[#0071e3]">
                    <svg class="w-7 h-7" fill="none" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                        <path stroke-linecap="round" stroke-linejoin="round" d="M20.25 8.511c.884.284 1.5 1.128 1.5 2.097v4.286c0 1.136-.847 2.1-1.98 2.193-.34.027-.68.052-1.02.072v3.091l-3-3c-1.354 0-2.694-.055-4.02-.163a2.115 2.115 0 01-.825-.242m9.345-8.334a2.126 2.126 0 00-.476-.095 48.64 48.64 0 00-8.048 0c-1.131.094-1.976 1.057-1.976 2.192v4.286c0 .837.46 1.58 1.155 1.951m9.345-8.334V6.637c0-1.621-1.152-3.026-2.76-3.235A48.455 48.455 0 0011.25 3c-2.115 0-4.198.137-6.24.402-1.608.209-2.76 1.614-2.76 3.235v6.226c0 1.621 1.152 3.026 2.76 3.235.577.075 1.157.14 1.74.194V21l4.155-4.155" />
                    </svg>
                </div>
                <h1 id="auth-title" class="text-2xl font-semibold tracking-tight text-slate-900">Seminar Box</h1>
                <p id="auth-subtitle" class="text-sm text-slate-500 mt-1.5">アカウントを設定してゼミに参加しましょう</p>
            </div>

            <form id="auth-form" class="space-y-5">
                <!-- アイコン写真アップロード -->
                <div class="flex flex-col items-center">
                    <div class="relative group">
                        <div id="auth-avatar-preview" class="w-20 h-20 rounded-full bg-white/60 border-2 border-white shadow-glass-sm flex items-center justify-center overflow-hidden text-slate-400">
                            <svg class="w-8 h-8" fill="none" stroke="currentColor" stroke-width="1.6" viewBox="0 0 24 24">
                                <path stroke-linecap="round" stroke-linejoin="round" d="M15.75 6a3.75 3.75 0 11-7.5 0 3.75 3.75 0 017.5 0zM4.501 20.118a7.5 7.5 0 0114.998 0A17.933 17.933 0 0112 21.75c-2.676 0-5.216-.584-7.499-1.632z" />
                            </svg>
                        </div>
                        <label for="avatar-file-input" class="absolute -bottom-1 -right-1 w-8 h-8 rounded-full bg-[#0071e3] hover:bg-[#0077ed] text-white shadow-md flex items-center justify-center cursor-pointer transition-transform active:scale-90" title="写真をアップロード">
                            <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="2" viewBox="0 0 24 24">
                                <path stroke-linecap="round" stroke-linejoin="round" d="M6.827 6.175A2.31 2.31 0 015.186 7.23c-.38.054-.757.112-1.134.175C2.999 7.58 2.25 8.507 2.25 9.574V18a2.25 2.25 0 002.25 2.25h15A2.25 2.25 0 0021.75 18V9.574c0-1.067-.75-1.994-1.802-2.169a47.865 47.865 0 00-1.134-.175 2.31 2.31 0 01-1.64-1.055l-.822-1.316a2.192 2.192 0 00-1.736-1.039 48.774 48.774 0 00-5.232 0 2.192 2.192 0 00-1.736 1.039l-.821 1.316z" />
                                <path stroke-linecap="round" stroke-linejoin="round" d="M16.5 12.75a4.5 4.5 0 11-9 0 4.5 4.5 0 019 0z" />
                            </svg>
                        </label>
                        <input type="file" id="avatar-file-input" accept="image/*" class="hidden" onchange="handleAvatarFileChange(event)">
                    </div>
                    <div class="flex items-center gap-3 mt-2">
                        <label for="avatar-file-input" class="text-xs font-medium text-[#0071e3] hover:underline cursor-pointer">アイコン写真を選択</label>
                        <button type="button" id="remove-avatar-btn" onclick="removePendingAvatar()" class="hidden text-xs font-medium text-slate-400 hover:text-rose-500 cursor-pointer">削除</button>
                    </div>
                </div>

                <!-- 名前入力 -->
                <div>
                    <label for="user-name-input" class="block text-xs font-medium text-slate-500 uppercase tracking-wider mb-2 ml-1">お名前</label>
                    <input 
                        type="text" 
                        id="user-name-input" 
                        required 
                        maxlength="24"
                        placeholder="例：佐藤 健太" 
                        class="glass-input w-full px-4 py-3.5 rounded-2xl text-base text-slate-800 placeholder-slate-400"
                    >
                </div>

                <!-- 役割選択 (学生 / 教授) -->
                <div>
                    <label class="block text-xs font-medium text-slate-500 uppercase tracking-wider mb-2 ml-1">立場</label>
                    <div class="grid grid-cols-2 gap-3">
                        <button type="button" id="role-student-btn" onclick="selectRole('student')" class="role-option flex flex-col items-center justify-center p-4 rounded-2xl border transition-all duration-200 cursor-pointer">
                            <svg class="w-6 h-6 mb-1.5" fill="none" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                                <path stroke-linecap="round" stroke-linejoin="round" d="M4.26 10.147a60.436 60.436 0 00-.491 6.347A48.627 48.627 0 0112 20.904a48.627 48.627 0 018.232-4.41 60.46 60.46 0 00-.491-6.347m-15.482 0a50.57 50.57 0 00-2.658-.813A59.905 59.905 0 0112 3.493a59.902 59.902 0 0110.399 5.84c-.896.248-1.783.52-2.658.814m-15.482 0A50.697 50.697 0 0112 13.489a50.702 50.702 0 017.74-3.342M6.75 15a.75.75 0 100-1.5.75.75 0 000 1.5zm0 0v-3.675A55.378 55.378 0 0112 8.443m-7.007 11.55A5.981 5.981 0 006.75 15.75v-1.5" />
                            </svg>
                            <span class="text-sm font-medium">学生</span>
                            <span class="text-[11px] opacity-70 mt-0.5">質問・回答</span>
                        </button>

                        <button type="button" id="role-professor-btn" onclick="selectRole('professor')" class="role-option flex flex-col items-center justify-center p-4 rounded-2xl border transition-all duration-200 cursor-pointer">
                            <svg class="w-6 h-6 mb-1.5" fill="none" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                                <path stroke-linecap="round" stroke-linejoin="round" d="M12 6.042A8.967 8.967 0 006 3.75c-1.052 0-2.062.18-3 .512v14.25A8.987 8.987 0 016 18c2.305 0 4.408.867 6 2.292m0-14.25a8.966 8.966 0 016-2.292c1.052 0 2.062.18 3 .512v14.25A8.987 8.987 0 0018 18a8.967 8.967 0 00-6 2.292m0-14.25v14.25" />
                            </svg>
                            <span class="text-sm font-medium">教授</span>
                            <span class="text-[11px] opacity-70 mt-0.5">回答・ピックアップ</span>
                        </button>
                    </div>
                </div>

                <!-- 送信ボタン -->
                <button type="submit" id="auth-submit-btn" class="w-full py-3.5 px-6 rounded-2xl bg-[#1d1d1f] hover:bg-black text-white font-medium text-sm tracking-wide shadow-lg shadow-black/10 transition-all active:scale-[0.98] mt-2 cursor-pointer">
                    はじめる
                </button>
            </form>

            <!-- ユーザーID表示（マルチユーザー識別用） -->
            <div id="user-id-section" class="hidden mt-6 pt-5 border-t border-slate-200/70">
                <div class="flex items-center justify-between gap-2 mb-1.5 ml-1">
                    <p class="text-[11px] font-medium text-slate-400 uppercase tracking-wider">あなたのアカウントID（自動ログイン中）</p>
                    <button type="button" onclick="copyUserId()" class="text-[11px] font-medium text-[#0071e3] hover:underline cursor-pointer">コピー</button>
                </div>
                <div id="display-user-id" class="px-3 py-2 rounded-xl bg-white/50 border border-white/80 text-[11px] font-mono text-slate-500 break-all select-all"></div>
            </div>
        </div>
    </div>

    <!-- =========================================================
         メインアプリケーション画面
         ========================================================= -->
    <div id="app-shell" class="hidden flex-1 flex flex-col w-full max-w-3xl mx-auto px-4 sm:px-6 pb-16">
        
        <!-- フローティング・グラスヘッダー -->
        <header class="sticky top-4 z-30 mt-4 mb-6">
            <div class="glass-panel shadow-glass rounded-full px-4 sm:px-5 py-2.5 flex items-center justify-between">
                <!-- ロゴ & リアルタイム同期インジケーター -->
                <div class="flex items-center gap-2.5">
                    <div class="w-8 h-8 rounded-full bg-white/80 border border-white flex items-center justify-center text-[#0071e3] shadow-sm">
                        <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="2.2" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" d="M8.625 12a.375.375 0 11-.75 0 .375.375 0 01.75 0zm0 0H8.25m4.125 0a.375.375 0 11-.75 0 .375.375 0 01.75 0zm0 0H12m4.125 0a.375.375 0 11-.75 0 .375.375 0 01.75 0zm0 0h-.375M21 12c0 4.556-4.03 8.25-9 8.25a9.764 9.764 0 01-2.555-.337A5.972 5.972 0 015.41 20.97a5.969 5.969 0 01-.474-.065 4.48 4.48 0 00.978-2.025c.09-.457-.133-.901-.467-1.226C3.93 16.178 3 14.189 3 12c0-4.556 4.03-8.25 9-8.25s9 3.694 9 8.25z" />
                        </svg>
                    </div>
                    <div class="flex items-center gap-2">
                        <span class="font-semibold text-[15px] tracking-tight text-slate-800">Seminar Box</span>
                        <span id="sync-badge" class="hidden sm:inline-flex items-center gap-1 px-2 py-0.5 rounded-full bg-emerald-500/10 text-emerald-700 text-[10px] font-medium" title="ゼミ全員とリアルタイム同期中">
                            <span class="w-1.5 h-1.5 rounded-full bg-emerald-500 animate-pulse"></span>
                            LIVE
                        </span>
                    </div>
                </div>

                <!-- 現在のユーザー情報（クリックでアカウント設定） -->
                <button onclick="openAuthModal()" class="group flex items-center gap-2.5 pl-1.5 pr-3 py-1 rounded-full bg-white/50 hover:bg-white/85 border border-white/80 transition-all shadow-sm cursor-pointer" title="アカウント設定を変更">
                    <div id="header-avatar" class="w-7 h-7 rounded-full flex items-center justify-center text-xs font-semibold text-white bg-slate-700 overflow-hidden shrink-0"></div>
                    <div class="hidden sm:flex flex-col items-start text-left">
                        <span id="header-username" class="text-xs font-semibold text-slate-800 leading-tight max-w-[110px] truncate"></span>
                        <span id="header-role" class="text-[10px] font-medium text-slate-500 leading-tight"></span>
                    </div>
                    <span id="header-role-mobile" class="sm:hidden text-xs font-semibold text-slate-700"></span>
                </button>
            </div>
        </header>

        <!-- 質問投稿カード -->
        <section class="glass-panel shadow-glass rounded-[26px] p-5 sm:p-6 mb-7 animate-fade-up">
            <form id="question-form">
                <textarea 
                    id="question-input" 
                    rows="3" 
                    maxlength="500"
                    placeholder="ゼミのテーマや授業で気になることを気軽に質問してみましょう..." 
                    class="w-full bg-transparent text-[15px] sm:text-base text-slate-800 placeholder-slate-400/90 resize-none focus:outline-none leading-relaxed"
                ></textarea>

                <!-- 質問添付画像のプレビュー -->
                <div id="question-image-preview-wrap" class="hidden mt-2 mb-3">
                    <div class="relative inline-block">
                        <img id="question-image-preview" src="" alt="添付画像プレビュー" class="max-h-48 rounded-2xl border border-white/80 shadow-sm object-cover">
                        <button type="button" onclick="clearQuestionImage()" class="absolute -top-2 -right-2 w-6 h-6 rounded-full bg-slate-900/80 hover:bg-black text-white flex items-center justify-center shadow-md cursor-pointer transition-transform active:scale-90" aria-label="画像を削除">
                            <svg class="w-3.5 h-3.5" fill="none" stroke="currentColor" stroke-width="2.2" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" d="M6 18L18 6M6 6l12 12"/></svg>
                        </button>
                    </div>
                </div>
                
                <div class="flex flex-wrap items-center justify-between gap-3 pt-4 mt-2 border-t border-slate-200/60">
                    <!-- 匿名トグル & 画像添付 -->
                    <div class="flex items-center gap-3.5">
                        <div class="flex items-center gap-2.5">
                            <button type="button" id="anon-toggle" role="switch" aria-checked="true" data-checked="true" onclick="toggleAnonymous()" class="ios-switch">
                                <span class="ios-switch-thumb"></span>
                            </button>
                            <div class="flex flex-col">
                                <span id="anon-label" class="text-xs font-semibold text-slate-700">匿名で送る</span>
                                <span id="anon-sublabel" class="text-[11px] text-slate-400">名前は表示されません</span>
                            </div>
                        </div>

                        <div class="h-6 w-px bg-slate-300/60"></div>

                        <!-- 質問用画像添付ボタン -->
                        <label for="question-image-input" class="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-full bg-white/55 hover:bg-white/90 border border-white/80 text-slate-600 hover:text-[#0071e3] text-xs font-medium transition-all cursor-pointer shadow-sm" title="画像を添付">
                            <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                                <path stroke-linecap="round" stroke-linejoin="round" d="M2.25 15.75l5.159-5.159a2.25 2.25 0 013.182 0l5.159 5.159m-1.5-1.5l1.409-1.409a2.25 2.25 0 013.182 0l2.909 2.909m-18 3.75h16.5a1.5 1.5 0 001.5-1.5V6a1.5 1.5 0 00-1.5-1.5H3.75A1.5 1.5 0 002.25 6v12a1.5 1.5 0 001.5 1.5zm10.5-11.25h.008v.008h-.008V8.25zm.375 0a.375.375 0 11-.75 0 .375.375 0 01.75 0z" />
                            </svg>
                            <span class="hidden sm:inline">画像</span>
                        </label>
                        <input type="file" id="question-image-input" accept="image/*" class="hidden" onchange="handleQuestionImageChange(event)">
                    </div>

                    <!-- 送信ボタン -->
                    <button type="submit" class="inline-flex items-center gap-1.5 px-5 py-2.5 rounded-full bg-[#0071e3] hover:bg-[#0077ed] text-white text-sm font-medium shadow-md shadow-blue-500/20 transition-all active:scale-95 cursor-pointer">
                        <span>質問を送る</span>
                        <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="2" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" d="M6 12L3.269 3.126A59.768 59.768 0 0121.485 12 59.77 59.77 0 013.27 20.876L5.999 12zm0 0h7.5" />
                        </svg>
                    </button>
                </div>
            </form>
        </section>

        <!-- フィルター・セグメントコントロール -->
        <div class="flex items-center justify-between gap-3 mb-5">
            <div class="glass-panel p-1 rounded-full inline-flex items-center gap-1 shadow-glass-sm w-full sm:w-auto">
                <button onclick="setFilter('all')" id="filter-all" class="filter-tab flex-1 sm:flex-none px-4 py-1.5 rounded-full text-xs sm:text-sm font-medium transition-all cursor-pointer">
                    すべて <span id="count-all" class="ml-1 opacity-60 text-xs">0</span>
                </button>
                <button onclick="setFilter('pickup')" id="filter-pickup" class="filter-tab flex-1 sm:flex-none px-4 py-1.5 rounded-full text-xs sm:text-sm font-medium transition-all cursor-pointer flex items-center justify-center gap-1">
                    <span>授業で回答</span>
                    <span id="count-pickup" class="opacity-60 text-xs">0</span>
                </button>
                <button onclick="setFilter('unanswered')" id="filter-unanswered" class="filter-tab flex-1 sm:flex-none px-4 py-1.5 rounded-full text-xs sm:text-sm font-medium transition-all cursor-pointer">
                    未回答 <span id="count-unanswered" class="ml-1 opacity-60 text-xs">0</span>
                </button>
            </div>
        </div>

        <!-- 質問タイムライン -->
        <main id="questions-list" class="space-y-4">
            <!-- JSによって描画されます -->
        </main>
    </div>

    <script type="module">
        import { initializeApp } from "https://www.gstatic.com/firebasejs/11.6.1/firebase-app.js";
        import { getAuth, signInAnonymously, signInWithCustomToken } from "https://www.gstatic.com/firebasejs/11.6.1/firebase-auth.js";
        import { getFirestore, doc, getDoc, setDoc, addDoc, updateDoc, onSnapshot, collection } from "https://www.gstatic.com/firebasejs/11.6.1/firebase-firestore.js";

        /* =========================================================
           Firebase 設定（デプロイ時はここを自分の設定に書き換え）
           ========================================================= */
        const appId = typeof __app_id !== 'undefined' ? __app_id : 'my-seminar-box';
        const firebaseConfig = typeof __firebase_config !== 'undefined'
            ? JSON.parse(__firebase_config)
            : {
                // ▼ Firebase Console の「プロジェクトの設定」からコピーした値を貼り付けてください ▼
                apiKey: "ここにapiKeyを貼り付け",
                authDomain: "ここにauthDomainを貼り付け",
                projectId: "ここにprojectIdを貼り付け",
                storageBucket: "ここにstorageBucketを貼り付け",
                messagingSenderId: "ここにmessagingSenderIdを貼り付け",
                appId: "ここにappIdを貼り付け"
            };

        const app = initializeApp(firebaseConfig);
        const db = getFirestore(app);
        const auth = getAuth(app);

        /* =========================================================
           状態管理
           ========================================================= */
        let authUser = null;        // Firebase Auth ユーザー
        let currentUser = null;     // { id, name, role: 'student' | 'professor', avatarUrl: '' }
        let selectedRoleInModal = 'student';
        let pendingAvatarDataUrl = '';       // モーダルで選択中のアイコン画像
        let pendingQuestionImageUrl = '';    // 質問フォームで添付中の画像
        const pendingAnswerImages = {};      // 回答フォームで添付中の画像 { [questionId]: dataUrl }
        let isAnonymous = true;
        let currentFilter = 'all';  // 'all' | 'pickup' | 'unanswered'
        let questions = [];         // リアルタイム同期される質問一覧
        let unsubscribeQuestions = null;

        /* =========================================================
           画像リサイズ・圧縮ユーティリティ（クラウド保存向けに最適化）
           ========================================================= */
        function compressImageFile(file, { maxWidth = 800, maxHeight = 800, squareCrop = false, quality = 0.72 } = {}) {
            return new Promise((resolve, reject) => {
                if (!file || !file.type.startsWith('image/')) {
                    reject(new Error('画像ファイルを選択してください'));
                    return;
                }
                const reader = new FileReader();
                reader.onerror = () => reject(new Error('画像の読み込みに失敗しました'));
                reader.onload = (ev) => {
                    const img = new Image();
                    img.onerror = () => reject(new Error('画像の解析に失敗しました'));
                    img.onload = () => {
                        const canvas = document.createElement('canvas');
                        const ctx = canvas.getContext('2d');

                        if (squareCrop) {
                            const size = Math.min(img.width, img.height);
                            const sx = (img.width - size) / 2;
                            const sy = (img.height - size) / 2;
                            canvas.width = maxWidth;
                            canvas.height = maxHeight;
                            ctx.drawImage(img, sx, sy, size, size, 0, 0, maxWidth, maxHeight);
                        } else {
                            let { width, height } = img;
                            const ratio = Math.min(maxWidth / width, maxHeight / height, 1);
                            width = Math.round(width * ratio);
                            height = Math.round(height * ratio);
                            canvas.width = width;
                            canvas.height = height;
                            ctx.drawImage(img, 0, 0, width, height);
                        }

                        const dataUrl = canvas.toDataURL('image/jpeg', quality);
                        resolve(dataUrl);
                    };
                    img.src = ev.target.result;
                };
                reader.readAsDataURL(file);
            });
        }

        /* =========================================================
           アプリ起動フロー（認証 → プロファイル自動復元 → リアルタイム購読）
           ========================================================= */
        async function initApp() {
            selectRole('student');
            document.getElementById('auth-form').addEventListener('submit', handleAuthSubmit);
            document.getElementById('question-form').addEventListener('submit', handleQuestionSubmit);

            try {
                // 1. 認証を最優先で完了させる
                if (typeof __initial_auth_token !== 'undefined' && __initial_auth_token) {
                    const cred = await signInWithCustomToken(auth, __initial_auth_token);
                    authUser = cred.user;
                } else {
                    const cred = await signInAnonymously(auth);
                    authUser = cred.user;
                }

                // 2. 保存済みの個人アカウント情報を確認（自動ログイン）
                const profileRef = doc(db, 'artifacts', appId, 'users', authUser.uid, 'profile', 'main');
                const profileSnap = await getDoc(profileRef);

                // 3. 共有タイムラインのリアルタイム購読を開始
                subscribeToQuestions();

                // 4. ローディング画面を閉じる
                hideLoadingScreen();

                if (profileSnap.exists()) {
                    const data = profileSnap.data();
                    currentUser = {
                        id: authUser.uid,
                        name: data.name,
                        role: data.role,
                        avatarUrl: data.avatarUrl || ''
                    };
                    enterApp(false);
                } else {
                    // 初回のみアカウント設定モーダルを表示
                    openAuthModal();
                }
            } catch (err) {
                console.error('Initialization error:', err);
                hideLoadingScreen();
                showToast('接続エラーが発生しました。Firebase設定を確認してください。');
            }
        }

        function hideLoadingScreen() {
            const loader = document.getElementById('loading-screen');
            if (!loader) return;
            loader.classList.add('opacity-0');
            setTimeout(() => loader.classList.add('hidden'), 250);
        }

        /* =========================================================
           リアルタイム質問購読 (onSnapshot)
           ========================================================= */
        function subscribeToQuestions() {
            if (!authUser) return;
            if (unsubscribeQuestions) unsubscribeQuestions();

            const questionsCol = collection(db, 'artifacts', appId, 'public', 'data', 'questions');

            unsubscribeQuestions = onSnapshot(
                questionsCol,
                (snapshot) => {
                    const loaded = [];
                    snapshot.forEach((docSnap) => {
                        const d = docSnap.data();
                        loaded.push({
                            id: docSnap.id,
                            content: d.content || '',
                            imageUrl: d.imageUrl || '',
                            authorName: d.authorName || '匿名',
                            authorAvatar: d.authorAvatar || '',
                            authorId: d.authorId || '',
                            authorRole: d.authorRole || 'student',
                            isAnonymous: Boolean(d.isAnonymous),
                            createdAtMs: d.createdAtMs || 0,
                            isPickedUp: Boolean(d.isPickedUp),
                            likedBy: Array.isArray(d.likedBy) ? d.likedBy : [],
                            answers: Array.isArray(d.answers) ? d.answers : []
                        });
                    });

                    // メモリ上で新しい順に並び替え
                    loaded.sort((a, b) => b.createdAtMs - a.createdAtMs);
                    questions = loaded;

                    if (currentUser) {
                        renderQuestions();
                    }
                },
                (error) => {
                    console.error('Realtime sync error:', error);
                    showToast('リアルタイム同期でエラーが発生しました');
                }
            );
        }

        /* =========================================================
           認証・アカウント設定ロジック（自動ログイン保存 + アイコン）
           ========================================================= */
        async function handleAvatarFileChange(e) {
            const file = e.target.files?.[0];
            if (!file) return;
            try {
                pendingAvatarDataUrl = await compressImageFile(file, {
                    maxWidth: 160,
                    maxHeight: 160,
                    squareCrop: true,
                    quality: 0.78
                });
                renderAuthAvatarPreview();
            } catch (err) {
                console.error(err);
                showToast('画像の読み込みに失敗しました');
            } finally {
                e.target.value = '';
            }
        }

        function removePendingAvatar() {
            pendingAvatarDataUrl = '';
            renderAuthAvatarPreview();
        }

        function renderAuthAvatarPreview() {
            const preview = document.getElementById('auth-avatar-preview');
            const removeBtn = document.getElementById('remove-avatar-btn');
            if (pendingAvatarDataUrl) {
                preview.innerHTML = `<img src="${pendingAvatarDataUrl}" alt="アイコンプレビュー" class="w-full h-full object-cover">`;
                removeBtn.classList.remove('hidden');
            } else {
                preview.innerHTML = `
                    <svg class="w-8 h-8" fill="none" stroke="currentColor" stroke-width="1.6" viewBox="0 0 24 24">
                        <path stroke-linecap="round" stroke-linejoin="round" d="M15.75 6a3.75 3.75 0 11-7.5 0 3.75 3.75 0 017.5 0zM4.501 20.118a7.5 7.5 0 0114.998 0A17.933 17.933 0 0112 21.75c-2.676 0-5.216-.584-7.499-1.632z" />
                    </svg>
                `;
                removeBtn.classList.add('hidden');
            }
        }

        function selectRole(role) {
            selectedRoleInModal = role;
            const studentBtn = document.getElementById('role-student-btn');
            const profBtn = document.getElementById('role-professor-btn');

            const activeClasses = ['bg-[#0071e3]/10', 'border-[#0071e3]', 'text-[#0071e3]', 'shadow-sm'];
            const inactiveClasses = ['bg-white/40', 'border-white/70', 'text-slate-600', 'hover:bg-white/70'];

            if (role === 'student') {
                studentBtn.classList.add(...activeClasses);
                studentBtn.classList.remove(...inactiveClasses);
                profBtn.classList.add(...inactiveClasses);
                profBtn.classList.remove(...activeClasses);
            } else {
                profBtn.classList.add(...activeClasses);
                profBtn.classList.remove(...inactiveClasses);
                studentBtn.classList.add(...inactiveClasses);
                studentBtn.classList.remove(...activeClasses);
            }
        }

        async function handleAuthSubmit(e) {
            e.preventDefault();
            if (!authUser) {
                showToast('認証を待機しています。少しお待ちください。');
                return;
            }

            const nameInput = document.getElementById('user-name-input');
            const submitBtn = document.getElementById('auth-submit-btn');
            const trimmedName = nameInput.value.trim();
            if (!trimmedName) return;

            submitBtn.disabled = true;
            const originalText = submitBtn.textContent;
            submitBtn.textContent = '保存中...';

            try {
                const profileData = {
                    name: trimmedName,
                    role: selectedRoleInModal,
                    avatarUrl: pendingAvatarDataUrl || '',
                    updatedAtMs: Date.now()
                };

                // 個人プロファイルをクラウドに保存（次回から自動ログイン）
                const profileRef = doc(db, 'artifacts', appId, 'users', authUser.uid, 'profile', 'main');
                await setDoc(profileRef, profileData);

                currentUser = {
                    id: authUser.uid,
                    name: trimmedName,
                    role: selectedRoleInModal,
                    avatarUrl: pendingAvatarDataUrl || ''
                };

                enterApp(true);
            } catch (err) {
                console.error('Profile save error:', err);
                showToast('設定の保存に失敗しました');
            } finally {
                submitBtn.disabled = false;
                submitBtn.textContent = originalText;
            }
        }

        function enterApp(showWelcomeToast) {
            updateHeaderUI();
            updateAnonLabels();
            closeAuthModal();

            document.getElementById('app-shell').classList.remove('hidden');
            renderQuestions();

            if (showWelcomeToast && currentUser) {
                const roleText = currentUser.role === 'professor' ? '教授' : '学生';
                showToast(`${currentUser.name}（${roleText}）として設定を保存しました`);
            }
        }

        function openAuthModal() {
            const modal = document.getElementById('auth-modal');
            const closeBtn = document.getElementById('close-auth-btn');
            const title = document.getElementById('auth-title');
            const subtitle = document.getElementById('auth-subtitle');
            const submitBtn = document.getElementById('auth-submit-btn');
            const userIdSection = document.getElementById('user-id-section');
            const displayUserId = document.getElementById('display-user-id');

            if (currentUser) {
                closeBtn.classList.remove('hidden');
                title.textContent = 'アカウント設定';
                subtitle.textContent = '名前・アイコン・立場を変更できます';
                submitBtn.textContent = '変更を保存';
                document.getElementById('user-name-input').value = currentUser.name;
                pendingAvatarDataUrl = currentUser.avatarUrl || '';
                selectRole(currentUser.role);
            } else {
                closeBtn.classList.add('hidden');
                title.textContent = 'Seminar Box';
                subtitle.textContent = '最初だけ名前と立場を登録しましょう';
                submitBtn.textContent = 'はじめる';
                pendingAvatarDataUrl = '';
            }
            renderAuthAvatarPreview();

            if (authUser) {
                userIdSection.classList.remove('hidden');
                displayUserId.textContent = authUser.uid;
            }

            modal.classList.remove('hidden');
            requestAnimationFrame(() => {
                modal.classList.remove('opacity-0');
            });
        }

        function closeAuthModal() {
            if (!currentUser) return;
            const modal = document.getElementById('auth-modal');
            modal.classList.add('opacity-0');
            setTimeout(() => {
                modal.classList.add('hidden');
            }, 220);
        }

        function copyUserId() {
            if (!authUser) return;
            const tempInput = document.createElement('textarea');
            tempInput.value = authUser.uid;
            document.body.appendChild(tempInput);
            tempInput.select();
            try {
                document.execCommand('copy');
                showToast('アカウントIDをコピーしました');
            } catch (err) {
                showToast('コピーに失敗しました');
            }
            document.body.removeChild(tempInput);
        }

        function updateHeaderUI() {
            if (!currentUser) return;
            const avatar = document.getElementById('header-avatar');
            const username = document.getElementById('header-username');
            const roleEl = document.getElementById('header-role');
            const roleMobile = document.getElementById('header-role-mobile');

            const initial = currentUser.name.charAt(0).toUpperCase();
            username.textContent = currentUser.name;

            if (currentUser.avatarUrl) {
                avatar.className = 'w-7 h-7 rounded-full overflow-hidden border border-white shadow-sm shrink-0';
                avatar.innerHTML = `<img src="${currentUser.avatarUrl}" alt="${escapeHtml(currentUser.name)}" class="w-full h-full object-cover">`;
            } else if (currentUser.role === 'professor') {
                avatar.className = 'w-7 h-7 rounded-full flex items-center justify-center text-xs font-semibold text-white bg-gradient-to-br from-[#0071e3] to-[#40a9ff] shadow-sm shrink-0';
                avatar.textContent = initial;
            } else {
                avatar.className = 'w-7 h-7 rounded-full flex items-center justify-center text-xs font-semibold text-white bg-gradient-to-br from-slate-600 to-slate-800 shadow-sm shrink-0';
                avatar.textContent = initial;
            }

            if (currentUser.role === 'professor') {
                roleEl.textContent = '教授アカウント';
                roleEl.className = 'text-[10px] font-semibold text-[#0071e3] leading-tight';
                roleMobile.textContent = '教授';
            } else {
                roleEl.textContent = '学生アカウント';
                roleEl.className = 'text-[10px] font-medium text-slate-500 leading-tight';
                roleMobile.textContent = '学生';
            }
        }

        /* =========================================================
           質問投稿・画像添付・匿名スイッチ
           ========================================================= */
        async function handleQuestionImageChange(e) {
            const file = e.target.files?.[0];
            if (!file) return;
            try {
                pendingQuestionImageUrl = await compressImageFile(file, {
                    maxWidth: 800,
                    maxHeight: 800,
                    squareCrop: false,
                    quality: 0.72
                });
                const wrap = document.getElementById('question-image-preview-wrap');
                const img = document.getElementById('question-image-preview');
                img.src = pendingQuestionImageUrl;
                wrap.classList.remove('hidden');
            } catch (err) {
                console.error(err);
                showToast('画像の読み込みに失敗しました');
            } finally {
                e.target.value = '';
            }
        }

        function clearQuestionImage() {
            pendingQuestionImageUrl = '';
            document.getElementById('question-image-preview').src = '';
            document.getElementById('question-image-preview-wrap').classList.add('hidden');
        }

        function toggleAnonymous() {
            isAnonymous = !isAnonymous;
            const toggle = document.getElementById('anon-toggle');
            toggle.setAttribute('data-checked', String(isAnonymous));
            toggle.setAttribute('aria-checked', String(isAnonymous));
            updateAnonLabels();
        }

        function updateAnonLabels() {
            const label = document.getElementById('anon-label');
            const sublabel = document.getElementById('anon-sublabel');
            if (isAnonymous) {
                label.textContent = '匿名で送る';
                sublabel.textContent = '名前は表示されません';
            } else {
                const displayName = currentUser ? currentUser.name : '登録名';
                label.textContent = `${displayName} として送る`;
                sublabel.textContent = '登録した名前が表示されます';
            }
        }

        async function handleQuestionSubmit(e) {
            e.preventDefault();
            if (!authUser || !currentUser) return;

            const textarea = document.getElementById('question-input');
            const content = textarea.value.trim();
            if (!content && !pendingQuestionImageUrl) {
                showToast('質問内容または画像を入力してください');
                return;
            }

            const submitBtn = e.target.querySelector('button[type="submit"]');
            submitBtn.disabled = true;

            try {
                const questionsCol = collection(db, 'artifacts', appId, 'public', 'data', 'questions');
                await addDoc(questionsCol, {
                    content: content,
                    imageUrl: pendingQuestionImageUrl || '',
                    authorName: isAnonymous ? '匿名' : currentUser.name,
                    authorAvatar: isAnonymous ? '' : (currentUser.avatarUrl || ''),
                    authorId: authUser.uid,
                    authorRole: currentUser.role,
                    isAnonymous: isAnonymous,
                    createdAtMs: Date.now(),
                    isPickedUp: false,
                    likedBy: [],
                    answers: []
                });

                textarea.value = '';
                clearQuestionImage();
                if (currentFilter === 'pickup') {
                    setFilter('all');
                }
                showToast(isAnonymous ? '匿名で質問を送信しました' : '質問を送信しました');
            } catch (err) {
                console.error('Submit question error:', err);
                showToast('質問の送信に失敗しました');
            } finally {
                submitBtn.disabled = false;
            }
        }

        /* =========================================================
           教授専用：授業ピックアップ機能 & 回答・画像添付・いいね機能
           ========================================================= */
        async function handleAnswerImageChange(e, questionId) {
            const file = e.target.files?.[0];
            if (!file) return;
            try {
                const dataUrl = await compressImageFile(file, {
                    maxWidth: 640,
                    maxHeight: 640,
                    squareCrop: false,
                    quality: 0.68
                });
                pendingAnswerImages[questionId] = dataUrl;
                updateAnswerImagePreview(questionId);
            } catch (err) {
                console.error(err);
                showToast('画像の読み込みに失敗しました');
            } finally {
                e.target.value = '';
            }
        }

        function clearAnswerImage(questionId) {
            delete pendingAnswerImages[questionId];
            updateAnswerImagePreview(questionId);
        }

        function updateAnswerImagePreview(questionId) {
            const wrap = document.getElementById(`answer-img-wrap-${questionId}`);
            const img = document.getElementById(`answer-img-preview-${questionId}`);
            if (!wrap || !img) return;
            const url = pendingAnswerImages[questionId];
            if (url) {
                img.src = url;
                wrap.classList.remove('hidden');
            } else {
                img.src = '';
                wrap.classList.add('hidden');
            }
        }

        function openLightbox(imageUrl) {
            if (!imageUrl) return;
            const modal = document.getElementById('image-lightbox');
            const img = document.getElementById('lightbox-img');
            img.src = imageUrl;
            modal.classList.remove('hidden');
            requestAnimationFrame(() => modal.classList.remove('opacity-0'));
        }

        function closeLightbox() {
            const modal = document.getElementById('image-lightbox');
            modal.classList.add('opacity-0');
            setTimeout(() => {
                modal.classList.add('hidden');
                document.getElementById('lightbox-img').src = '';
            }, 180);
        }

        async function togglePickup(questionId) {
            if (!authUser || !currentUser || currentUser.role !== 'professor') return;

            const q = questions.find(item => item.id === questionId);
            if (!q) return;

            const nextState = !q.isPickedUp;
            try {
                const qRef = doc(db, 'artifacts', appId, 'public', 'data', 'questions', questionId);
                await updateDoc(qRef, { isPickedUp: nextState });
                showToast(nextState ? '授業で回答する質問にピックアップしました' : 'ピックアップを解除しました');
            } catch (err) {
                console.error('Pickup update error:', err);
                showToast('更新に失敗しました');
            }
        }

        async function toggleLike(questionId) {
            if (!authUser) return;

            const q = questions.find(item => item.id === questionId);
            if (!q) return;

            const hasLiked = q.likedBy.includes(authUser.uid);
            const updatedLikes = hasLiked
                ? q.likedBy.filter(uid => uid !== authUser.uid)
                : [...q.likedBy, authUser.uid];

            try {
                const qRef = doc(db, 'artifacts', appId, 'public', 'data', 'questions', questionId);
                await updateDoc(qRef, { likedBy: updatedLikes });
            } catch (err) {
                console.error('Like update error:', err);
                showToast('更新に失敗しました');
            }
        }

        async function submitAnswer(e, questionId) {
            e.preventDefault();
            if (!authUser || !currentUser) return;

            const input = document.getElementById(`answer-input-${questionId}`);
            const text = input.value.trim();
            const attachedImage = pendingAnswerImages[questionId] || '';
            if (!text && !attachedImage) {
                showToast('回答内容または画像を入力してください');
                return;
            }

            const q = questions.find(item => item.id === questionId);
            if (!q) return;

            const submitBtn = e.target.querySelector('button[type="submit"]');
            submitBtn.disabled = true;

            try {
                const newAnswer = {
                    id: 'a-' + Date.now() + '-' + Math.random().toString(36).slice(2, 6),
                    authorId: authUser.uid,
                    authorName: currentUser.name,
                    authorAvatar: currentUser.avatarUrl || '',
                    authorRole: currentUser.role,
                    content: text,
                    imageUrl: attachedImage,
                    createdAtMs: Date.now()
                };

                const qRef = doc(db, 'artifacts', appId, 'public', 'data', 'questions', questionId);
                await updateDoc(qRef, {
                    answers: [...q.answers, newAnswer]
                });

                input.value = '';
                clearAnswerImage(questionId);
                showToast('回答を投稿しました');
            } catch (err) {
                console.error('Answer submit error:', err);
                showToast('回答の投稿に失敗しました（画像サイズが大きすぎる可能性があります）');
            } finally {
                submitBtn.disabled = false;
            }
        }

        function setFilter(filter) {
            currentFilter = filter;
            renderQuestions();
        }

        /* =========================================================
           タイムライン描画
           ========================================================= */
        function renderQuestions() {
            const container = document.getElementById('questions-list');

            const totalCount = questions.length;
            const pickupCount = questions.filter(q => q.isPickedUp).length;
            const unansweredCount = questions.filter(q => q.answers.length === 0).length;

            document.getElementById('count-all').textContent = totalCount;
            document.getElementById('count-pickup').textContent = pickupCount;
            document.getElementById('count-unanswered').textContent = unansweredCount;

            ['all', 'pickup', 'unanswered'].forEach(tab => {
                const el = document.getElementById(`filter-${tab}`);
                if (tab === currentFilter) {
                    el.classList.add('bg-white/95', 'text-slate-900', 'shadow-sm');
                    el.classList.remove('text-slate-500', 'hover:text-slate-800');
                } else {
                    el.classList.remove('bg-white/95', 'text-slate-900', 'shadow-sm');
                    el.classList.add('text-slate-500', 'hover:text-slate-800');
                }
            });

            let filtered = questions;
            if (currentFilter === 'pickup') {
                filtered = questions.filter(q => q.isPickedUp);
            } else if (currentFilter === 'unanswered') {
                filtered = questions.filter(q => q.answers.length === 0);
            }

            if (filtered.length === 0) {
                container.innerHTML = `
                    <div class="glass-panel rounded-[26px] p-12 text-center shadow-glass-sm animate-fade-up">
                        <div class="w-12 h-12 mx-auto mb-3 rounded-2xl bg-white/60 border border-white flex items-center justify-center text-slate-400">
                            <svg class="w-6 h-6" fill="none" stroke="currentColor" stroke-width="1.6" viewBox="0 0 24 24">
                                <path stroke-linecap="round" stroke-linejoin="round" d="M21 21l-5.197-5.197m0 0A7.5 7.5 0 105.196 5.196a7.5 7.5 0 0010.607 10.607z" />
                            </svg>
                        </div>
                        <p class="text-sm font-medium text-slate-600">該当する質問はまだありません</p>
                        <p class="text-xs text-slate-400 mt-1">上のボックスから最初の質問を送ってみましょう</p>
                    </div>
                `;
                return;
            }

            const isProfessor = currentUser && currentUser.role === 'professor';
            const myUid = authUser ? authUser.uid : '';

            container.innerHTML = filtered.map(q => {
                const cardClass = q.isPickedUp ? 'glass-panel glass-pickup shadow-pickup' : 'glass-panel shadow-glass hover:shadow-glass-hover';
                const likedByMe = q.likedBy.includes(myUid);
                const likeCount = q.likedBy.length;

                const pickupBadgeHtml = q.isPickedUp ? `
                    <div class="inline-flex items-center gap-1.5 px-3 py-1 rounded-full bg-[#0071e3]/10 border border-[#0071e3]/20 text-[#0071e3] text-[11px] font-semibold mb-3">
                        <svg class="w-3.5 h-3.5" fill="currentColor" viewBox="0 0 20 20">
                            <path d="M9.049 2.927c.3-.921 1.603-.921 1.902 0l1.07 3.292a1 1 0 00.95.69h3.462c.969 0 1.371 1.24.588 1.81l-2.8 2.034a1 1 0 00-.364 1.118l1.07 3.292c.3.921-.755 1.688-1.54 1.118l-2.8-2.034a1 1 0 00-1.175 0l-2.8 2.034c-.784.57-1.838-.197-1.539-1.118l1.07-3.292a1 1 0 00-.364-1.118L2.98 8.72c-.783-.57-.38-1.81.588-1.81h3.461a1 1 0 00.951-.69l1.07-3.292z"/>
                        </svg>
                        <span>ゼミの授業で回答予定</span>
                    </div>
                ` : '';

                const pickupButtonHtml = isProfessor ? `
                    <button onclick="togglePickup('${q.id}')" class="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-full text-xs font-medium transition-all cursor-pointer active:scale-95 ${
                        q.isPickedUp 
                        ? 'bg-[#0071e3] text-white shadow-sm shadow-blue-500/25' 
                        : 'bg-white/60 hover:bg-white text-slate-600 border border-white/80'
                    }">
                        <svg class="w-3.5 h-3.5" fill="${q.isPickedUp ? 'currentColor' : 'none'}" stroke="currentColor" stroke-width="2" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" d="M11.48 3.499a.562.562 0 011.04 0l2.125 5.111a.563.563 0 00.475.345l5.518.442c.499.04.701.663.321.988l-4.204 3.602a.563.563 0 00-.182.557l1.285 5.385a.562.562 0 01-.84.61l-4.725-2.885a.563.563 0 00-.586 0L6.982 20.54a.562.562 0 01-.84-.61l1.285-5.386a.562.562 0 00-.182-.557l-4.204-3.602a.563.563 0 01.321-.988l5.518-.442a.563.563 0 00.475-.345L11.48 3.5z" />
                        </svg>
                        <span>${q.isPickedUp ? 'ピックアップ中' : '授業でピックアップ'}</span>
                    </button>
                ` : '';

                const authorAvatar = q.isAnonymous ? `
                    <div class="w-8 h-8 rounded-full bg-slate-200/70 border border-white flex items-center justify-center text-slate-500 shrink-0">
                        <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="2" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" d="M15.75 6a3.75 3.75 0 11-7.5 0 3.75 3.75 0 017.5 0zM4.501 20.118a7.5 7.5 0 0114.998 0A17.933 17.933 0 0112 21.75c-2.676 0-5.216-.584-7.499-1.632z" />
                        </svg>
                    </div>
                ` : (q.authorAvatar ? `
                    <img src="${q.authorAvatar}" alt="${escapeHtml(q.authorName)}" class="w-8 h-8 rounded-full object-cover border border-white shadow-sm shrink-0">
                ` : `
                    <div class="w-8 h-8 rounded-full ${q.authorRole === 'professor' ? 'bg-[#0071e3]' : 'bg-slate-700'} text-white text-xs font-semibold flex items-center justify-center shadow-sm shrink-0">
                        ${escapeHtml(q.authorName.charAt(0))}
                    </div>
                `);

                const questionImageHtml = q.imageUrl ? `
                    <div class="mb-4">
                        <img src="${q.imageUrl}" alt="質問の添付画像" onclick="openLightbox(this.src)" class="max-h-72 rounded-2xl border border-white/80 shadow-sm object-cover cursor-zoom-in hover:opacity-95 transition-opacity">
                    </div>
                ` : '';

                const answersHtml = q.answers.map(ans => {
                    const isProfAns = ans.authorRole === 'professor';
                    const ansAvatarHtml = ans.authorAvatar ? `
                        <img src="${ans.authorAvatar}" alt="${escapeHtml(ans.authorName)}" class="w-6 h-6 rounded-full object-cover border border-white shadow-sm shrink-0">
                    ` : `
                        <div class="w-6 h-6 rounded-full ${isProfAns ? 'bg-[#0071e3]' : 'bg-slate-600'} text-white text-[10px] font-semibold flex items-center justify-center shrink-0">
                            ${escapeHtml((ans.authorName || '?').charAt(0))}
                        </div>
                    `;
                    const ansImageHtml = ans.imageUrl ? `
                        <div class="mt-2">
                            <img src="${ans.imageUrl}" alt="回答の添付画像" onclick="openLightbox(this.src)" class="max-h-56 rounded-xl border border-white/80 shadow-sm object-cover cursor-zoom-in hover:opacity-95 transition-opacity">
                        </div>
                    ` : '';

                    return `
                        <div class="rounded-2xl p-3.5 sm:p-4 ${isProfAns ? 'bg-white/75 border border-blue-200/70' : 'bg-white/45 border border-white/70'}">
                            <div class="flex items-center justify-between gap-2 mb-1.5">
                                <div class="flex items-center gap-2">
                                    ${ansAvatarHtml}
                                    <span class="text-xs font-semibold text-slate-800">${escapeHtml(ans.authorName)}</span>
                                    ${isProfAns 
                                        ? '<span class="px-2 py-0.5 rounded-full bg-[#0071e3]/10 text-[#0071e3] text-[10px] font-semibold">教授</span>' 
                                        : '<span class="px-2 py-0.5 rounded-full bg-slate-500/10 text-slate-500 text-[10px] font-medium">ゼミ生</span>'
                                    }
                                </div>
                                <span class="text-[11px] text-slate-400">${escapeHtml(formatRelativeTime(ans.createdAtMs))}</span>
                            </div>
                            ${ans.content ? `<p class="text-sm text-slate-700 leading-relaxed whitespace-pre-wrap">${escapeHtml(ans.content)}</p>` : ''}
                            ${ansImageHtml}
                        </div>
                    `;
                }).join('');

                const pendingAnsImg = pendingAnswerImages[q.id] || '';

                return `
                    <article class="${cardClass} rounded-[26px] p-5 sm:p-6 transition-all duration-300 animate-fade-up">
                        ${pickupBadgeHtml}

                        <!-- カード上部：投稿者情報と教授用ピックアップボタン -->
                        <div class="flex items-center justify-between gap-3 mb-3.5">
                            <div class="flex items-center gap-2.5">
                                ${authorAvatar}
                                <div>
                                    <div class="flex items-center gap-1.5">
                                        <span class="text-sm font-semibold text-slate-800">${escapeHtml(q.authorName)}</span>
                                        ${!q.isAnonymous && q.authorRole === 'professor' ? '<span class="px-1.5 py-0.5 rounded-full bg-[#0071e3]/10 text-[#0071e3] text-[10px] font-semibold">教授</span>' : ''}
                                    </div>
                                    <span class="text-[11px] text-slate-400">${escapeHtml(formatRelativeTime(q.createdAtMs))}</span>
                                </div>
                            </div>
                            ${pickupButtonHtml}
                        </div>

                        <!-- 質問本文 & 添付画像 -->
                        ${q.content ? `<p class="text-[15px] sm:text-base text-slate-800 leading-relaxed whitespace-pre-wrap mb-4">${escapeHtml(q.content)}</p>` : ''}
                        ${questionImageHtml}

                        <!-- アクションバー（気になる / 回答数） -->
                        <div class="flex items-center gap-4 pb-4 border-b border-slate-200/60">
                            <button onclick="toggleLike('${q.id}')" class="inline-flex items-center gap-1.5 text-xs font-medium transition-colors cursor-pointer ${likedByMe ? 'text-[#0071e3]' : 'text-slate-500 hover:text-slate-800'}">
                                <svg class="w-4 h-4" fill="${likedByMe ? 'currentColor' : 'none'}" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                                    <path stroke-linecap="round" stroke-linejoin="round" d="M21 8.25c0-2.485-2.099-4.5-4.688-4.5-1.935 0-3.597 1.126-4.312 2.733-.715-1.607-2.377-2.733-4.313-2.733C5.1 3.75 3 5.765 3 8.25c0 7.22 9 12 9 12s9-4.78 9-12z" />
                                </svg>
                                <span>気になる ${likeCount > 0 ? likeCount : ''}</span>
                            </button>
                            <div class="inline-flex items-center gap-1.5 text-xs font-medium text-slate-500">
                                <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                                    <path stroke-linecap="round" stroke-linejoin="round" d="M12 20.25c4.97 0 9-3.694 9-8.25s-4.03-8.25-9-8.25S3 7.444 3 12c0 2.104.859 4.023 2.273 5.48.432.447.74 1.04.586 1.641a4.483 4.483 0 01-.923 1.785A5.969 5.969 0 006 21c1.282 0 2.47-.402 3.445-1.087.81.22 1.668.337 2.555.337z" />
                                </svg>
                                <span>回答 ${q.answers.length}件</span>
                            </div>
                        </div>

                        <!-- 回答セクション -->
                        <div class="mt-4 space-y-2.5">
                            ${answersHtml}

                            <!-- 回答の添付画像プレビュー -->
                            <div id="answer-img-wrap-${q.id}" class="${pendingAnsImg ? '' : 'hidden'} pt-1">
                                <div class="relative inline-block">
                                    <img id="answer-img-preview-${q.id}" src="${pendingAnsImg}" alt="回答画像プレビュー" class="max-h-32 rounded-xl border border-white/80 shadow-sm object-cover">
                                    <button type="button" onclick="clearAnswerImage('${q.id}')" class="absolute -top-2 -right-2 w-5 h-5 rounded-full bg-slate-900/80 hover:bg-black text-white flex items-center justify-center shadow-md cursor-pointer" aria-label="画像を削除">
                                        <svg class="w-3 h-3" fill="none" stroke="currentColor" stroke-width="2.2" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" d="M6 18L18 6M6 6l12 12"/></svg>
                                    </button>
                                </div>
                            </div>

                            <!-- 回答入力フォーム -->
                            <form onsubmit="submitAnswer(event, '${q.id}')" class="flex items-center gap-2 pt-1">
                                <label for="answer-img-input-${q.id}" class="w-9 h-9 rounded-full bg-white/55 hover:bg-white/90 border border-white/80 flex items-center justify-center text-slate-500 hover:text-[#0071e3] transition-all cursor-pointer shrink-0 shadow-sm" title="画像を添付">
                                    <svg class="w-4 h-4" fill="none" stroke="currentColor" stroke-width="1.8" viewBox="0 0 24 24">
                                        <path stroke-linecap="round" stroke-linejoin="round" d="M2.25 15.75l5.159-5.159a2.25 2.25 0 013.182 0l5.159 5.159m-1.5-1.5l1.409-1.409a2.25 2.25 0 013.182 0l2.909 2.909m-18 3.75h16.5a1.5 1.5 0 001.5-1.5V6a1.5 1.5 0 00-1.5-1.5H3.75A1.5 1.5 0 002.25 6v12a1.5 1.5 0 001.5 1.5zm10.5-11.25h.008v.008h-.008V8.25zm.375 0a.375.375 0 11-.75 0 .375.375 0 01.75 0z" />
                                    </svg>
                                </label>
                                <input type="file" id="answer-img-input-${q.id}" accept="image/*" class="hidden" onchange="handleAnswerImageChange(event, '${q.id}')">
                                <input 
                                    type="text" 
                                    id="answer-input-${q.id}" 
                                    maxlength="400"
                                    placeholder="${currentUser ? escapeHtml(currentUser.name) : ''}として回答を書く..." 
                                    class="glass-input flex-1 px-4 py-2.5 rounded-full text-sm text-slate-800 placeholder-slate-400"
                                >
                                <button type="submit" class="px-4 py-2.5 rounded-full bg-slate-900/90 hover:bg-black text-white text-xs font-medium transition-all active:scale-95 cursor-pointer shrink-0">
                                    返信
                                </button>
                            </form>
                        </div>
                    </article>
                `;
            }).join('');
        }

        /* =========================================================
           ユーティリティ（相対時間・トースト通知・XSS対策）
           ========================================================= */
        function formatRelativeTime(timestampMs) {
            if (!timestampMs) return '';
            const diffSec = Math.floor((Date.now() - timestampMs) / 1000);
            if (diffSec < 60) return 'たった今';
            const diffMin = Math.floor(diffSec / 60);
            if (diffMin < 60) return `${diffMin}分前`;
            const diffHour = Math.floor(diffMin / 60);
            if (diffHour < 24) return `${diffHour}時間前`;
            const d = new Date(timestampMs);
            return `${d.getMonth() + 1}/${d.getDate()} ${String(d.getHours()).padStart(2, '0')}:${String(d.getMinutes()).padStart(2, '0')}`;
        }

        function showToast(message) {
            const container = document.getElementById('toast-container');
            const toast = document.createElement('div');
            toast.className = 'glass-panel-strong shadow-glass px-4 py-3 rounded-2xl text-xs sm:text-sm font-medium text-slate-800 text-center animate-fade-up pointer-events-auto';
            toast.textContent = message;
            container.appendChild(toast);

            setTimeout(() => {
                toast.style.transition = 'opacity 0.3s ease, transform 0.3s ease';
                toast.style.opacity = '0';
                toast.style.transform = 'translateY(8px)';
                setTimeout(() => toast.remove(), 300);
            }, 2600);
        }

        function escapeHtml(str) {
            if (!str) return '';
            return String(str)
                .replace(/&/g, '&amp;')
                .replace(/</g, '&lt;')
                .replace(/>/g, '&gt;')
                .replace(/"/g, '&quot;')
                .replace(/'/g, '&#039;');
        }

        // HTMLのイベントハンドラから呼び出せるようにグローバルへ公開
        window.selectRole = selectRole;
        window.openAuthModal = openAuthModal;
        window.closeAuthModal = closeAuthModal;
        window.copyUserId = copyUserId;
        window.handleAvatarFileChange = handleAvatarFileChange;
        window.removePendingAvatar = removePendingAvatar;
        window.handleQuestionImageChange = handleQuestionImageChange;
        window.clearQuestionImage = clearQuestionImage;
        window.handleAnswerImageChange = handleAnswerImageChange;
        window.clearAnswerImage = clearAnswerImage;
        window.openLightbox = openLightbox;
        window.closeLightbox = closeLightbox;
        window.toggleAnonymous = toggleAnonymous;
        window.togglePickup = togglePickup;
        window.toggleLike = toggleLike;
        window.submitAnswer = submitAnswer;
        window.setFilter = setFilter;

        // 起動実行
        initApp();
    </script>
</body>
</html>

