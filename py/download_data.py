import os
import ssl
import requests
import urllib3
import time
import random   # 增加随机延迟
from requests.adapters import HTTPAdapter
from urllib3.util.retry import Retry

# --- 1. 暴力绕过 SSL 验证 (保留) ---
urllib3.disable_warnings(urllib3.exceptions.InsecureRequestWarning)

# --- 2. 配置高鲁棒性的 Session ---
session = requests.Session()
# 设置重试策略：如果失败，自动重试 3 次，且每次间隔时间加长
retries = Retry(total=3, backoff_factor=1, status_forcelist=[500, 502, 503, 504])
session.mount('http://', HTTPAdapter(max_retries=retries))
session.mount('https://', HTTPAdapter(max_retries=retries))

# 猴子补丁：强制 requests 使用这个 session 设置
old_merge_environment_settings = requests.Session.merge_environment_settings
def new_merge_environment_settings(self, url, proxies, stream, verify, cert):
    settings = old_merge_environment_settings(self, url, proxies, stream, verify, cert)
    settings['verify'] = False
    settings['timeout'] = 15    # 增加超时时间到 15 秒，应对 504 错误
    return settings
requests.Session.merge_environment_settings = new_merge_environment_settings

ssl._create_default_https_context = ssl._create_unverified_context
# ---------------------------------------------

import akshare as ak
import pandas as pd

DATA_DIR = "./market_data/minutes"

def download_stock_minutes(symbol, period='1'):
    try:
        print(f"开始下载 {symbol} 的 {period}分钟线...")
        
        # AkShare 内部会自动使用 requests，会受到我们上面 Session 补丁的影响
        df = ak.stock_zh_a_hist_min_em(
            symbol=symbol, 
            period=period, 
            adjust="qfq", 
            start_date="2024-01-01 09:30:00", 
            end_date="2026-04-12 15:00:00"
        )
        
        if df.empty:
            print(f"警告：{symbol} 未获取到数据")
            return

        if len(df.columns) == 8:
            df.columns = ['datetime', 'open', 'close', 'high', 'low', 'volume', 'amount', 'amplitude']
            
            df['datetime'] = pd.to_datetime(df['datetime'])
            if not os.path.exists(DATA_DIR):
                os.makedirs(DATA_DIR)
            
            file_name = f"{symbol}_{period}m.parquet"
            save_path = os.path.join(DATA_DIR, file_name)
            df.to_parquet(save_path, engine='pyarrow', compression='snappy', index=False)
            print(f"成功保存：{save_path} (共 {len(df)} 行数据)")
        else:
            print(f"列数不匹配: {symbol}")

    except Exception as e:
        print(f"下载 {symbol} 出错: {e}")

if __name__ == "__main__":
    # 获取成分股列表（这一步已经稳了）
    try:
        df_cons = ak.index_stock_cons(symbol="000300")
        stocks = df_cons['品种代码'].tolist()
    except:
        stocks = ["600519", "000001", "601318", "000651"]

    # 尝试下载前 10 只
    for s in stocks[:10]:
        download_stock_minutes(s)
        # 增加随机延迟，模仿人类行为，减轻代理压力
        time.sleep(random.uniform(1.0, 3.0)) 

    print("\n[任务完成] 请检查目录。")