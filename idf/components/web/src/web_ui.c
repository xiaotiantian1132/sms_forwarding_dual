#include "web/web_ui.h"

#include <stddef.h>

/* 由 EMBED_TXTFILES 生成 */
extern const char _binary_index_html_start[];
extern const char _binary_index_html_end[];

/* 直接把嵌入式页面整块交给 httpd 分块发送：
 * 原实现逐字节 sbuf_append_char + 每 2KB 一次 httpd_resp_send_chunk，
 * 306KB 页面要做 306K 次追加和 ~150 次堆块分配/释放，在 C3 仅 ~40KB 空闲堆时
 * 会迅速碎片化并让 Web 首页卡死。httpd_resp_send_chunk 会按 TCP MSS 自行分片，
 * 传入整块只读指针不会额外拷贝整页。 */
esp_err_t web_ui_render_to(web_ui_sink_t sink, void *user)
{
    const char *tmpl = _binary_index_html_start;
    size_t len = (size_t)(_binary_index_html_end - _binary_index_html_start);
    while (len > 0) {
        char c = tmpl[len - 1];
        if (c != 0 && c != 10 && c != 13) {
            break;
        }
        len--;
    }
    return sink(user, tmpl, len);
}
