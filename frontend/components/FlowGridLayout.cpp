/******************************************************************************
    Copyright (C) 2026 by Taylor Giampaolo <warchamp7@obsproject.com>

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
******************************************************************************/

#include "FlowGridLayout.hpp"

#include <QWidget>

FlowGridLayout::FlowGridLayout(QWidget *parent, int margin, int hSpacing, int vSpacing)
	: FlowLayout(parent, margin, hSpacing, vSpacing)
{
}

FlowGridLayout::FlowGridLayout(int margin, int hSpacing, int vSpacing) : FlowLayout(margin, hSpacing, vSpacing) {}

int FlowGridLayout::heightForWidth(int width) const
{
	int height = doLayout(QRect(0, 0, width, 0), true);
	return height;
}

void FlowGridLayout::setGeometry(const QRect &rect)
{
	QLayout::setGeometry(rect);
	doLayout(rect, false);
}

int FlowGridLayout::doLayout(const QRect &rect, bool testOnly) const
{
	int left, top, right, bottom;
	getContentsMargins(&left, &top, &right, &bottom);
	QRect effectiveRect = rect.adjusted(+left, +top, -right, -bottom);

	int x = effectiveRect.x();
	int y = effectiveRect.y();
	int lineHeight = 0;

	int spaceX = horizontalSpacing();
	int spaceY = verticalSpacing();

	const QSize fixedSize = minimumItemSize();

	int columnTotal = !fixedSize.isEmpty() ? effectiveRect.width() / fixedSize.width() : 1;
	int columnSpacing = spaceX * (columnTotal - 1);
	int cellWidth = std::floor(static_cast<float>(effectiveRect.width() - columnSpacing - 1) / columnTotal);

	const QSize cellSize = QSize{cellWidth, fixedSize.height()};

	for (QLayoutItem *item : std::as_const(itemList)) {
		const QSize itemSize = cellSize;

		int nextX = x + itemSize.width() + spaceX;

		if (nextX - spaceX > effectiveRect.right() && lineHeight > 0) {
			x = effectiveRect.x();
			y = y + lineHeight + spaceY;
			nextX = x + itemSize.width() + spaceX;
			lineHeight = 0;
		}

		if (!testOnly) {
			item->setGeometry(QRect(QPoint(x, y), itemSize));
		}

		x = nextX;
		lineHeight = itemSize.height();
	}

	return y + lineHeight - rect.y() + bottom;
}

QSize FlowGridLayout::minimumItemSize() const
{
	QSize size;
	for (const QLayoutItem *item : std::as_const(itemList)) {
		size = size.expandedTo(item->minimumSize());
	}

	return size;
}
