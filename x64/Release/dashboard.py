import streamlit as st
import pandas as pd
import time
import plotly.express as px

st.set_page_config(page_title="GigaRoute Dashboard", layout="wide", page_icon="⚡")

st.markdown("""
<style>
.stApp {
    background-color: #0E1117; 
}
[data-testid="stMetricLabel"] {
    color: #FF69B4 !important;
    font-weight: bold;
}
[data-testid="stMetricValue"] {
    color: #FF69B4 !important;
}
[data-testid="stMetricDelta"] {
    color: #00FF00 !important;
}
h1, h2, h3 {
    color: white !important;
}
</style>
""", unsafe_allow_html=True)

st.title("⚡ GigaRoute: Distributed GPU Router")
st.markdown("### System Status: 🟢 ONLINE | Mode: MPI + CUDA Acceleration")

placeholder = st.empty()

while True:
    try:
        df = pd.read_csv("router_data.csv")
        data = dict(zip(df.iloc[:, 0], df.iloc[:, 1]))

        total = int(data.get('Total Packets', 0))
        time_val = data.get('Time Taken') or data.get('Processing Time (s)') or 1
        time_taken = float(time_val)
        speed = (total / time_taken) / 1000000.0 if time_taken > 0 else 0
        drops = int(data.get('Firewall Drops', 0))

        forwarded = total - drops
        if forwarded < 0:
            forwarded = 0

        with placeholder.container():
            k1, k2, k3, k4 = st.columns(4)
            k1.metric("🚀 Throughput", f"{speed:.2f} Mpps", "GPU Speed")
            k2.metric("📦 Total Packets", f"{total:,}")
            k3.metric("🛡️ Firewall Drops", f"{drops:,}", delta_color="inverse")
            k4.metric("⏱️ Latency", f"{time_taken:.4f} s")

            st.write("---")

            c1, c2 = st.columns(2)

            if total == drops:
                df_class = pd.DataFrame({'Class': ['Blocked Traffic'], 'Count': [1]})
            else:
                df_class = pd.DataFrame({
                    'Class': ['Class A', 'Class B', 'Class C'],
                    'Count': [data.get('Class A', 0), data.get('Class B', 0), data.get('Class C', 0)]
                })

            fig_pie = px.pie(
                df_class,
                values='Count',
                names='Class',
                title='Traffic Classification',
                color_discrete_sequence=['#00CC96', '#EF553B', '#636EFA']
            )

            df_sec = pd.DataFrame({
                'Status': ['Allowed', 'Blocked'],
                'Count': [total - drops, drops]
            })

            fig_bar = px.bar(
                df_sec,
                x='Status',
                y='Count',
                title='Firewall Activity',
                color='Status',
                color_discrete_map={'Allowed': '#00CC96', 'Blocked': '#EF553B'}
            )

            c1.plotly_chart(fig_pie, use_container_width=True)
            c2.plotly_chart(fig_bar, use_container_width=True)

    except Exception:
        time.sleep(1)

    time.sleep(1)
