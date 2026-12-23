FROM oven/bun:1.3.14-slim@sha256:d56a2534ffd262e92c12fd3249d3924d296d97086da773f821d7d0477435ea04
WORKDIR /app
COPY src ./src
COPY package.json ./
USER bun
EXPOSE 8098/tcp 65001/udp
HEALTHCHECK --interval=30s --timeout=5s --start-period=20s --retries=3 CMD ["bun", "src/healthcheck.ts"]
ENTRYPOINT ["bun", "src/cli.ts"]
